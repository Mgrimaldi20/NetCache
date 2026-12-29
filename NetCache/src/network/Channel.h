#ifndef NETCACHE_NETWORK_CHANNEL_H
#define NETCACHE_NETWORK_CHANNEL_H

#include <string>
#include <unordered_set>
#include <memory>
#include <shared_mutex>
#include <cstdint>

#include "framework/log/Log.h"

#include "Client.h"

/*
* Class: Channel
* Handles inter-client communication on channels, clients can join, leave and broadcast data on channels.
* Only unique clients can join a channel, the same client cannot join the same channel multiple times.
* A channel can only be created by a ChannelManager factory instance, as its a managed object.
*
*	Join: Add a client to a channel
*	Leave: Remove a client from a channel
*	Broadcast: Send a message to all clients connected to the channel
*	GetNumClients: Returns the number of clients connected to the channel
*/
class Channel
{
public:
	Channel(std::string channelname, std::shared_ptr<Log> log);
	~Channel();

	void Join(std::shared_ptr<Client> client);
	void Leave(std::shared_ptr<Client> client);

	void Broadcast(std::shared_ptr<const std::string> message);

	std::size_t GetNumClients() const;

private:
	mutable std::shared_mutex mtx;

	std::unordered_set<std::shared_ptr<Client>> clients;

	std::string channelname;
	std::shared_ptr<Log> log;
};

#endif
