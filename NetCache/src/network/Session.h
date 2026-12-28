#ifndef NETCACHE_NETWORK_SESSION_H
#define NETCACHE_NETWORK_SESSION_H

#include <memory>
#include <string>
#include <string_view>
#include <cstdint>
#include <atomic>
#include <functional>

#include "framework/CmdDispatcher.h"
#include "framework/log/Log.h"

#include "protocol/Framer.h"
#include "protocol/Parser.h"

#include "Client.h"
#include "Asio.h"

/*
* Class: Session
* A session that represents a clients connection and all active session information.
* Handles reading from and writing to channels that the client is connected to.
* Implements the client interface, the session is a client.
* 
*	Start: Creates the Reader and Writer coroutines when a client connects
*	GetAddr: Returns the clients IP address
*	Send: Broadcasts a message on a channel
*/
class Session : public Client, public std::enable_shared_from_this<Session>
{
public:
	using DisconnectCallbackFn = std::function<void(std::shared_ptr<Session>)>;

	Session(
		asio::ip::tcp::socket socket,
		std::shared_ptr<CmdDispatcher> dispatcher,
		std::unique_ptr<Framer> framer,
		std::unique_ptr<Parser> parser,
		std::shared_ptr<Log> log,
		std::size_t buffercap,
		DisconnectCallbackFn DscCbFn = {}
	);

	virtual ~Session();

	void Start();
	void Close();

	std::string_view GetAddr() override final;
	void Send(std::shared_ptr<const std::string> message) override final;

private:
	asio::awaitable<bool> AsyncSend(std::string message);

	asio::awaitable<void> Reader();
	asio::awaitable<void> Writer();

	asio::experimental::concurrent_channel<void(asio::error_code, std::shared_ptr<const std::string>)> writechannel;

	asio::ip::tcp::socket socket;
	std::shared_ptr<CmdDispatcher> dispatcher;
	std::unique_ptr<Framer> framer;
	std::unique_ptr<Parser> parser;
	std::shared_ptr<Log> log;

	DisconnectCallbackFn DscCbFn;

	std::atomic<bool> closing;

	std::string address;
};

#endif
