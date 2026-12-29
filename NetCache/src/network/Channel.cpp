#include "Channel.h"

Channel::Channel(std::string channelname, std::shared_ptr<Log> log)
	: mtx(),
	clients(),
	channelname(std::move(channelname)),
	log(std::move(log))
{
	this->log->Info("Channel: {} has been created", this->channelname);
}

Channel::~Channel()
{
	log->Info("Channel: {} has been closed", this->channelname);
}

void Channel::Join(std::shared_ptr<Client> client)
{
	if (!client)
		return;

	std::unique_lock lock(mtx);

	auto [it, inserted] = clients.insert(std::move(client));

	if (inserted)
		log->Info("Client: {} has joined Channel: {}", (*it)->GetAddr(), channelname);
}

void Channel::Leave(std::shared_ptr<Client> client)
{
	if (!client)
		return;

	std::unique_lock lock(mtx);

	if (clients.erase(client) > 0)
		log->Info("Client: {} has left Channel: {}", client->GetAddr(), channelname);
}

void Channel::Broadcast(std::shared_ptr<const std::string> message)
{
	if (!message)
		return;

	std::shared_lock lock(mtx);

	for (const auto &client : clients)
		client->Send(message);
}

std::size_t Channel::GetNumClients() const
{
	std::shared_lock lock(mtx);

	return clients.size();
}
