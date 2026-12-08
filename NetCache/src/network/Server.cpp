#include <system_error>

#include "Server.h"

constexpr int NET_SIGINT = SIGINT;
constexpr int NET_SIGTERM = SIGTERM;

Server::Server(
	asio::io_context &ioctx,
	asio::ip::port_type port,
	std::shared_ptr<CmdDispatcher> dispatcher,
	std::shared_ptr<Log> log,
	std::atomic<bool> &endserver,
	std::condition_variable &cleanupcv,
	Session::DisconnectCallbackFn DscCbFn
)
	: ioctx(ioctx),
	dispatcher(std::move(dispatcher)),
	log(std::move(log)),
	endserver(endserver),
	cleanupcv(cleanupcv),
	signals(ioctx, NET_SIGINT, NET_SIGTERM),
	acceptor(ioctx, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
{
	RegisterSignals();

	// start the server and listen for incoming connections on the specified port number
	asio::co_spawn(ioctx, Listener(std::move(DscCbFn)), asio::detached);

	this->log->Info("Server started, listening on port: {}", port);
	this->log->Info("Press Ctrl/Cmd + C to exit...");
}

Server::~Server()
{
	log->Info("Shutting down the Server");

	signals.cancel();
}

asio::awaitable<void> Server::Listener(Session::DisconnectCallbackFn DscCbFn)
{
	try
	{
		while (true)
		{
			asio::error_code ec;
			auto socket = co_await acceptor.async_accept(asio::redirect_error(asio::use_awaitable, ec));

			if (ec)
			{
				if (ec == asio::error::operation_aborted)
				{
					log->Info("Operation aborted: Listener stopped");
					co_return;
				}

				log->Error("Async accept failed: {}", ec.message());
				continue;
			}

			std::make_shared<Session>(std::move(socket), dispatcher, log, 64, DscCbFn)->Start();
		}
	}

	catch (const std::exception &e)
	{
		log->Error("Listener exiting due to exception: {}", e.what());
	}
}

void Server::RegisterSignals()
{
	// register signal handler for graceful shutdown or restart
	signals.async_wait([this](const std::error_code &ec, int signal)
	{
		constexpr auto GetSignalStr = [](int signal)
		{
			switch (signal)
			{
				case NET_SIGINT: return "NET_SIGINT";
				case NET_SIGTERM: return "NET_SIGTERM";
				default: return "UNKNOWN";
			}
		};
			
		if (ec)
		{
			if (ec == asio::error::operation_aborted)
				return;

			log->Error("Signal handler error: {}", ec.message());
			return;
		}

		log->Info("Signal received: {} : {}", signal, GetSignalStr(signal));

		Stop();
	});
}

void Server::Stop()
{
	log->Info("Stopping the Server");

	asio::error_code ec;

	acceptor.cancel(ec);
	acceptor.close(ec);

	endserver.get().store(true);
	cleanupcv.get().notify_all();
}
