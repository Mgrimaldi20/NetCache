#include <stdexcept>
#include <format>
#include <memory>
#include <bit>

#include "FramerImpl.h"

FramerImpl::FramerImpl(std::shared_ptr<Log> log)
	: log(std::move(log)),
	pending(),
	unconsumed(),
	clearpending(false)
{
	log->Info("New Framer created for Client");
}

FramerImpl::~FramerImpl()
{
	log->Info("Closing Framer for Client");
}

void FramerImpl::Push(std::string_view data)
{
	ClearPrevFrame();
	unconsumed = data;
}

std::optional<std::string_view> FramerImpl::NextFrame()
{
	ClearPrevFrame();

	if (unconsumed.empty())
		return std::nullopt;

	if (!pending.empty())
	{
		if (pending.size() < NC_HEADER_SIZE)
		{
			const std::size_t req = NC_HEADER_SIZE - pending.size();
			const std::size_t amnt = std::min(req, unconsumed.size());

			pending.append(unconsumed.substr(0, amnt));
			unconsumed.remove_prefix(amnt);

			if (pending.size() < NC_HEADER_SIZE)
				return std::nullopt;
		}

		const std::size_t framesize = GetFrameSize(pending);
		if (pending.size() < framesize)
		{
			if (pending.capacity() < framesize)
				pending.reserve(framesize);

			const std::size_t req = framesize - pending.size();
			const std::size_t amnt = std::min(req, unconsumed.size());

			pending.append(unconsumed.substr(0, amnt));
			unconsumed.remove_prefix(amnt);

			if (pending.size() < framesize)
				return std::nullopt;
		}

		clearpending = true;
		return std::string_view(pending.data(), framesize);
	}

	if (unconsumed.size() < NC_HEADER_SIZE)
	{
		pending.assign(unconsumed);
		unconsumed = {};
		return std::nullopt;
	}

	const std::size_t framesize = GetFrameSize(unconsumed);
	if (unconsumed.size() < framesize)
	{
		pending.reserve(framesize);
		pending.assign(unconsumed);
		unconsumed = {};
		return std::nullopt;
	}

	std::string_view frame = unconsumed.substr(0, framesize);
	unconsumed.remove_prefix(framesize);

	return frame;
}

std::uint32_t FramerImpl::ReadUInt32(std::string_view bytes)
{
	constexpr std::size_t UINT32_SIZE = sizeof(std::uint32_t);

	if (bytes.size() < UINT32_SIZE)
		throw std::runtime_error("Insufficient data for 32 bit integer read");

	std::uint32_t value = 0;
	std::memcpy(&value, bytes.data(), sizeof(value));

	if constexpr (std::endian::native == std::endian::little)
		value = std::byteswap(value);

	return value;
}

void FramerImpl::ClearPrevFrame()
{
	if (clearpending)
	{
		pending.clear();

		if (pending.capacity() > NC_LARGE_FRAME_SIZE)
			pending.shrink_to_fit();

		clearpending = false;
	}
}

std::size_t FramerImpl::GetFrameSize(std::string_view data)
{
	if (data.size() < NC_HEADER_SIZE)
		throw std::runtime_error("Insufficient data to read NC frame header");

	if (data[0] != NC_PROTO_NAME[0] || data[1] != NC_PROTO_NAME[1])
	{
		throw std::runtime_error(
			std::format(
				"Invalid magic, expected: {}, got: 0x{:02x}{:02x}",
				NC_PROTO_NAME,
				static_cast<unsigned char>(data[0]),
				static_cast<unsigned char>(data[1])
			)
		);
	}

	std::uint8_t version = static_cast<std::uint8_t>(data[2]);
	if (version != NETCACHE_VERSION)
		throw std::runtime_error(std::format("Invalid version, expected: {}, got: {}", NETCACHE_VERSION, version));

	constexpr size_t START_REMAINING_LEN_OFFSET = 3;
	std::uint32_t remaininglen = ReadUInt32(data.substr(START_REMAINING_LEN_OFFSET));

	if (remaininglen > std::numeric_limits<std::size_t>::max() - NC_HEADER_SIZE)
		throw std::runtime_error("Frame size overflow");

	const std::size_t framesize = NC_HEADER_SIZE + static_cast<std::size_t>(remaininglen);
	if (framesize > NC_MAX_FRAME_SIZE)
		throw std::runtime_error("Frame exceeds maximum size");

	return framesize;
}
