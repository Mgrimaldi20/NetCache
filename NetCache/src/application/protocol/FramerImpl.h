#ifndef NETCACHE_APPLICATION_PROTOCOL_FRAMERIMPL_H
#define NETCACHE_APPLICATION_PROTOCOL_FRAMERIMPL_H

#include <memory>
#include <cstdint>
#include <string_view>
#include <string>

#include "framework/log/Log.h"

#include "protocol/Framer.h"

/*
* Class: FramerImpl
* Implementation of the Framer interface to ensure that all packets for a message arrive.
* This creates a frame, a frame can then be parsed to get the individual components or params of the protocol.
*
*	Push: Pushes arbitrary bytes from the stream into an internal buffer for consumption
*	NextFrame: Takes the pushed bytes and splits them up into protocol frames to return them as they fully form
*/
class FramerImpl : public Framer
{
public:
	FramerImpl(std::shared_ptr<Log> log);
	virtual ~FramerImpl();

	void Push(std::string_view data) override final;
	std::optional<std::string_view> NextFrame() override final;

private:
	static constexpr std::string_view NC_PROTO_NAME = "NC";
	static constexpr std::uint8_t NC_VERSION = 1;
	static constexpr std::size_t NC_HEADER_SIZE = 7;
	static constexpr std::size_t NC_MAX_FRAME_SIZE = 64 * 1024 * 1024;
	static constexpr std::size_t NC_LARGE_FRAME_SIZE = 64 * 1024;

	static std::uint32_t ReadUInt32(std::string_view bytes);

	void ClearPrevFrame();
	std::size_t GetFrameSize(std::string_view data);

	std::shared_ptr<Log> log;

	std::string pending;
	std::string_view unconsumed;
	bool clearpending;
};

#endif
