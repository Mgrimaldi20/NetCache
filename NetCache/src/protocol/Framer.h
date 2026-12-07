#ifndef NETCACHE_PROTOCOL_FRAMER_H
#define NETCACHE_PROTOCOL_FRAMER_H

#include <string_view>
#include <optional>

/*
* Class: Framer
* The main interface to represent a framer, ensures that all packets for a message arrive.
* This creates a frame, a frame can then be parsed to get the individual components or params of the protocol.
* 
*	Push: Pushes arbitrary bytes from the stream into an internal buffer for consumption
*	NextFrame: Takes the pushed bytes and splits them up into protocol frames to return them as they fully form
*/
class Framer
{
public:
	Framer() = default;
	virtual ~Framer() = default;

	virtual void Push(std::string_view data) = 0;
	virtual std::optional<std::string_view> NextFrame() = 0;
};

#endif
