#include <exception>
#include <system_error>
#include <optional>
#include <array>
#include <span>
#include <vector>
#include <ranges>
#include <utility>

#include "protocol/netcache/FramerImpl.h"
#include "protocol/netcache/ParserImpl.h"

#include "Session.h"

Session::Session(
	asio::ip::tcp::socket socket,
	std::shared_ptr<CmdDispatcher> dispatcher,
	std::shared_ptr<Log> log,
	std::size_t buffercap,
	DisconnectCallbackFn DscCbFn
)
	: writechannel(socket.get_executor(), buffercap),
	framer(std::make_unique<FramerImpl>(log)),
	parser(std::make_unique<ParserImpl>(log)),
	socket(std::move(socket)),
	dispatcher(std::move(dispatcher)),
	log(std::move(log)),
	DscCbFn(std::move(DscCbFn)),
	closing(false)
{
	asio::error_code ec;
	auto ep = this->socket.remote_endpoint(ec);
	clientaddr = ec ? "unknown" : ep.address().to_string();

	log->Info("New session started with Client: {}", clientaddr);
}

Session::~Session()
{
	log->Info("Session ended with Client: {}", clientaddr);
}

void Session::Start()
{
	using namespace asio::experimental::awaitable_operators;

	asio::co_spawn(
		socket.get_executor(),
		[](std::shared_ptr<Session> self) -> asio::awaitable<void>
		{
			co_await (self->Reader() && self->Writer());
		}(shared_from_this()),
		asio::detached
	);
}

std::string_view Session::GetAddr()
{
	return clientaddr;
}

void Session::Send(std::string message)
{
	if (!writechannel.try_send(asio::error_code{}, std::move(message)))
		log->Error("Write channel full or closed, dropping message");
}

asio::awaitable<bool> Session::AsyncSend(std::string message)
{
	asio::error_code ec;

	co_await writechannel.async_send(
		asio::error_code{},
		std::move(message),
		asio::redirect_error(asio::use_awaitable, ec)
	);

	co_return !ec;
}

asio::awaitable<void> Session::Reader()
{
	try
	{
		std::array<char, 1024> data;

		while (true)
		{
			asio::error_code ec;

			std::size_t n = co_await socket.async_read_some(
				asio::buffer(data, data.size()),
				asio::redirect_error(asio::use_awaitable, ec)
			);

			if (ec == asio::error::operation_aborted || ec == asio::error::eof)
				break;

			if (ec)
				throw std::system_error(ec);

			log->Debug(
				"Received data from Client {}: [{} bytes] :: {}",
				clientaddr,
				n,
				std::span<char>(data).subspan(0, n)
			);

			framer->Push(std::string_view(data.data(), n));

			while (auto frame = framer->NextFrame())
			{
				Parser::ParsedCmd parsedcmd = parser->Parse(*frame);
				std::optional<std::string> res = dispatcher->Dispatch(parsedcmd);

				if (res)
				{
					if (!co_await AsyncSend(std::move(*res)))
						co_return;
				}
			}
		}
	}

	catch (const std::exception &e)
	{
		if (!closing)
			log->Error("Session Reader error: {}", e.what());
	}

	Close();
}

asio::awaitable<void> Session::Writer()
{
	try
	{
		std::vector<std::string> batch;
		std::vector<asio::const_buffer> buffers;

		std::size_t maxbatchsize = 64;

		batch.reserve(maxbatchsize);
		buffers.reserve(maxbatchsize);

		while (true)
		{
			asio::error_code ec;

			batch.clear();
			buffers.clear();

			std::string message = co_await writechannel.async_receive(asio::redirect_error(asio::use_awaitable, ec));

			if (ec == asio::error::operation_aborted || ec == asio::experimental::error::channel_closed)
				break;

			if (ec)
				throw std::system_error(ec);

			batch.push_back(std::move(message));

			while (batch.size() < maxbatchsize)
			{
				bool more = writechannel.try_receive([&](asio::error_code recvec, std::string msg)
				{
					if (!recvec)
						batch.push_back(std::move(msg));
				});

				if (!more)
					break;
			}

			std::size_t totalbytes = 0;

			for (const auto &msg : batch)
			{
				buffers.push_back(asio::buffer(msg));
				totalbytes += msg.size();
			}

			co_await asio::async_write(socket, buffers, asio::redirect_error(asio::use_awaitable, ec));

			if (ec == asio::error::operation_aborted)
				break;

			if (ec)
				throw std::system_error(ec);

			log->Debug(
				"Wrote {} message(s) to Client {}: [{} bytes] :: {}",
				batch.size(),
				clientaddr,
				totalbytes,
				batch | std::views::transform([](const std::string &s)
				{
					return std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t *>(s.data()), s.size());
				})
			);
		}
	}

	catch (const std::exception &e)
	{
		if(!closing)
			log->Error("Session Writer error: {}", e.what());
	}

	Close();
}

void Session::Close()
{
	if (closing.exchange(true))
		return;

	asio::error_code ec;
	socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
	socket.cancel(ec);

	writechannel.close();

	if (auto CbFn = std::exchange(DscCbFn, nullptr))
		CbFn(shared_from_this());
}
