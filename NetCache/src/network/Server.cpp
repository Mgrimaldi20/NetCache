#include <system_error>

#include "protocol/Framer.h"
#include "protocol/Parser.h"

#include "Server.h"

constexpr int NET_SIGINT = SIGINT;
constexpr int NET_SIGTERM = SIGTERM;

Server::Server(
	asio::ip::port_type port,
	asio::thread_pool &pool,
	std::shared_ptr<ProtocolFactory> protofactory,
	std::shared_ptr<CmdDispatcher> dispatcher,
	std::shared_ptr<Log> log,
	Session::DisconnectCallbackFn DscCbFn
)
	: log(std::move(log)),
	signals(pool, NET_SIGINT, NET_SIGTERM),
	acceptor(pool, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port)),
	stopping(false),
	sessionsmtx(),
	sessions()
{
	RegisterSignals();

	// start the server and listen for incoming connections on the specified port number
	asio::co_spawn(
		pool,
		Listener(port, pool, std::move(protofactory), std::move(dispatcher), std::move(DscCbFn)),
		asio::detached
	);

	this->log->Info("Server started, listening on port: {}", port);
	this->log->Info("Press Ctrl/Cmd + C to exit...");
}

Server::~Server()
{
	log->Info("Shutting down the Server");

	signals.cancel();
}

asio::awaitable<void> Server::Listener(
	asio::ip::port_type port,
	asio::thread_pool &pool,
	std::shared_ptr<ProtocolFactory> protofactory,
	std::shared_ptr<CmdDispatcher> dispatcher,
	Session::DisconnectCallbackFn DscCbFn
)
{
	try
	{
		while (true)
		{
			asio::error_code ec;
			auto socket = co_await acceptor.async_accept(
				asio::make_strand(pool),
				asio::redirect_error(asio::use_awaitable, ec)
			);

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

			auto DisconnectCb = [this, DscCbFn](std::shared_ptr<Session> s)
			{
				{
					std::lock_guard lock(sessionsmtx);
					sessions.erase(s.get());
				}

				if (DscCbFn)
					DscCbFn(std::move(s));
			};

			auto session = std::make_shared<Session>(
				std::move(socket),
				dispatcher,
				protofactory->CreateFramer(),
				protofactory->CreateParser(),
				log,
				64,
				DisconnectCb
			);

			{
				std::lock_guard lock(sessionsmtx);
				sessions.emplace(session.get(), session);
			}

			session->Start();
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
	if (stopping.exchange(true))
		return;

	log->Info("Stopping the Server");

	asio::error_code ec;
	acceptor.cancel(ec);

	{
		std::lock_guard lock(sessionsmtx);

		for (auto &[ptr, weak] : sessions)
		{
			if (auto session = weak.lock())
				session->Close();
		}
	}
}
