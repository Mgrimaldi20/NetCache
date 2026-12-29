#ifndef NETCACHE_NETWORK_CHANNELMANAGER_H
#define NETCACHE_NETWORK_CHANNELMANAGER_H

#include <memory>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <cstdint>

#include "framework/log/Log.h"
#include "framework/StringHash.h"

#include "Client.h"
#include "Channel.h"

/*
* Class: ChannelManager
* A manager for all of the channels, responsible for channel creation, destruction, and communication.
* Also stores a reverse map for easy channel deletions upon session disconnect that shouldnt lock up the manager.
*
*	Publish: Writes a message into a specified channel
*	Subscribe: Connects a client to a specified channel or creates the channel if it doesnt exist
*	Unsubscribe: Removes a client from a channel and also removes the channel if there are no active connections
*	Exists: Check if a channel with the specified name exists
*	GetNumChannels: Returns the number of channels that exist
*/
class ChannelManager
{
public:
	ChannelManager(std::shared_ptr<Log> log);
	~ChannelManager();

	bool Publish(std::string_view channelname, std::shared_ptr<const std::string> message);
	void Subscribe(const std::string &channelname, std::shared_ptr<Client> client);
	void Unsubscribe(std::string_view channelname, const std::shared_ptr<Client> &client);

	void RemoveClient(const std::shared_ptr<Client> &client);

	bool Exists(std::string_view channelname);

	std::size_t GetNumChannels();

private:
	mutable std::shared_mutex mtx;

	std::unordered_map<std::string, std::shared_ptr<Channel>, StringHash, std::equal_to<>> channels;
	std::unordered_map<std::shared_ptr<Client>, std::unordered_set<std::string, StringHash, std::equal_to<>>> clients;

	std::shared_ptr<Log> log;
};

#endif
