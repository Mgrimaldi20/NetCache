#ifndef NETCACHE_PROTOCOL_NETCACHE_FRAMERIMPL_H
#define NETCACHE_PROTOCOL_NETCACHE_FRAMERIMPL_H

#include <memory>
#include <cstdint>
#include <string_view>
#include <string>

#include "framework/log/Log.h"

#include "protocol/Framer.h"

class FramerImpl : public Framer
{
public:
	FramerImpl(std::shared_ptr<Log> log);
	virtual ~FramerImpl();

	void Feed(std::string_view data, FrameCallbackFn CbFn) override final;

private:
	static constexpr std::string_view NC_PROTO_NAME = "NC";
	static constexpr std::uint8_t NC_VERSION = 1;
	static constexpr std::size_t NC_HEADER_SIZE = 7;
	static constexpr std::size_t NC_MAX_FRAME_SIZE = 64 * 1024 * 1024;
	static constexpr std::size_t NC_LARGE_FRAME_SIZE = 64 * 1024;

	static std::uint32_t ReadUInt32(std::string_view bytes);

	std::size_t GetFrameSize(std::string_view data);

	std::shared_ptr<Log> log;

	std::string pending;
};

#endif
