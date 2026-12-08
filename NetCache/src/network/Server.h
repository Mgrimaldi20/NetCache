#ifndef NETCACHE_NETWORK_SERVER_H
#define NETCACHE_NETWORK_SERVER_H

#include <memory>
#include <functional>

#include "framework/CmdDispatcher.h"
#include "framework/log/Log.h"

#include "Session.h"
#include "Asio.h"

/*
* Class: Server
* The main server class, responsible for accepting incoming connections and spawning sessions.
* The server will run on a single thread, and coroutines will be used to handle async accepts.
*/
class Server
{
public:
	Server(
		asio::io_context &ioctx,
		asio::ip::port_type port,
		std::shared_ptr<CmdDispatcher> dispatcher,
		std::shared_ptr<Log> log,
		std::atomic<bool> &endserver,
		std::condition_variable &cleanupcv,
		Session::DisconnectCallbackFn DscCbFn = nullptr
	);

	Server(const Server &) = delete;
	Server &operator=(const Server &) = delete;

	Server(Server &&) = default;
	Server &operator=(Server &&) = default;

	~Server();

private:
	asio::awaitable<void> Listener(Session::DisconnectCallbackFn DscCbFn);

	void RegisterSignals();
	void Stop();

	std::reference_wrapper<asio::io_context> ioctx;
	asio::ip::port_type port;
	std::shared_ptr<CmdDispatcher> dispatcher;
	std::shared_ptr<Log> log;

	std::reference_wrapper<std::atomic<bool>> endserver;
	std::reference_wrapper<std::condition_variable> cleanupcv;

	asio::signal_set signals;
	asio::ip::tcp::acceptor acceptor;
};

#endif
