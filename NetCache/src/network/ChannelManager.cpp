#include "ChannelManager.h"

ChannelManager::ChannelManager(std::shared_ptr<Log> log)
	: mtx(),
	channels(),
	clients(),
	log(std::move(log))
{
	this->log->Info("Channel Manager started");
}

ChannelManager::~ChannelManager()
{
	log->Info("Shutting down the Channel Manager");
}

bool ChannelManager::Publish(std::string_view channelname, std::shared_ptr<const std::string> message)
{
	if (!message)
		return false;

	std::shared_ptr<Channel> channel;

	{
		std::shared_lock lock(mtx);

		auto it = channels.find(channelname);

		if (it == channels.end())
			return false;

		channel = it->second;
	}

	channel->Broadcast(std::move(message));

	return true;
}

void ChannelManager::Subscribe(const std::string &channelname, std::shared_ptr<Client> client)
{
	if (!client)
		return;

	std::unique_lock lock(mtx);

	auto [it, inserted] = channels.try_emplace(channelname, nullptr);

	if (inserted)
		it->second = std::make_shared<Channel>(channelname, log);

	clients[client].insert(channelname);

	it->second->Join(std::move(client));
}

void ChannelManager::Unsubscribe(std::string_view channelname, const std::shared_ptr<Client>&client)
{
	if (!client)
		return;

	std::unique_lock lock(mtx);

	auto ch = channels.find(channelname);

	if (ch == channels.end())
		return;

	ch->second->Leave(client);

	if (ch->second->GetNumClients() == 0)
		channels.erase(ch);

	auto cl = clients.find(client);

	if (cl != clients.end())
	{
		cl->second.erase(channelname);

		if (cl->second.empty())
			clients.erase(cl);
	}
}

void ChannelManager::RemoveClient(const std::shared_ptr<Client>&client)
{
	if (!client)
		return;

	std::unique_lock lock(mtx);

	auto cl = clients.find(client);

	if (cl == clients.end())
		return;

	for (const auto &channelname : cl->second)
	{
		auto ch = channels.find(channelname);

		if (ch != channels.end())
		{
			ch->second->Leave(client);

			if (ch->second->GetNumClients() == 0)
				channels.erase(ch);
		}
	}

	clients.erase(cl);
}

bool ChannelManager::Exists(std::string_view channelname)
{
	std::shared_lock lock(mtx);

	return channels.contains(channelname);
}

std::size_t ChannelManager::GetNumChannels()
{
	std::shared_lock lock(mtx);

	return channels.size();
}
