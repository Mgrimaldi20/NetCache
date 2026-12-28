#ifndef NETCACHE_NETWORK_CLIENT_H
#define NETCACHE_NETWORK_CLIENT_H

#include <string_view>
#include <string>
#include <memory>

/*
* Class: Client
* An interface representing a client object in the system, and its properties.
* Derived classes should implement the Send() function for inter-client communication.
* 
*	GetAddr: Pure virtual function, designed to get the IP of the client
*	Send: Pure virtual function, designed for sending data
*/
class Client
{
public:
	Client() = default;
	virtual ~Client() = default;

	virtual std::string_view GetAddr() = 0;
	virtual void Send(std::shared_ptr<const std::string> message) = 0;
};

#endif
