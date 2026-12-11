#ifndef NETCACHE_NETWORK_SERVER_H
#define NETCACHE_NETWORK_SERVER_H

#include <memory>
#include <unordered_map>
#include <mutex>
#include <atomic>

#include "framework/CmdDispatcher.h"
#include "framework/log/Log.h"

#include "protocol/ProtocolFactory.h"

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
		asio::ip::port_type port,
		asio::thread_pool &pool,
		std::shared_ptr<ProtocolFactory> protofactory,
		std::shared_ptr<CmdDispatcher> dispatcher,
		std::shared_ptr<Log> log,
		Session::DisconnectCallbackFn DscCbFn = nullptr
	);

	Server(const Server &) = delete;
	Server &operator=(const Server &) = delete;

	Server(Server &&) = default;
	Server &operator=(Server &&) = default;

	~Server();

private:
	asio::awaitable<void> Listener(
		asio::ip::port_type port,
		asio::thread_pool &pool,
		std::shared_ptr<ProtocolFactory> protofactory,
		std::shared_ptr<CmdDispatcher> dispatcher,
		Session::DisconnectCallbackFn DscCbFn
	);

	void RegisterSignals();
	void Stop();

	std::shared_ptr<Log> log;

	asio::signal_set signals;
	asio::ip::tcp::acceptor acceptor;

	std::atomic<bool> stopping;

	std::mutex sessionsmtx;
	std::unordered_map<Session *, std::weak_ptr<Session>> sessions;
};

#endif
