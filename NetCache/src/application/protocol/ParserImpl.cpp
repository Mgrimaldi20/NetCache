#include <stdexcept>
#include <memory>

#include "ParserImpl.h"

ParserImpl::ParserImpl(std::shared_ptr<Log> log)
	: log(std::move(log))
{
	log->Info("New Parser created for Client");
}

ParserImpl::~ParserImpl()
{
	log->Info("Closing Parser for Client");
}

std::optional<Parser::ParsedCmd> ParserImpl::Parse(std::string_view frame)
{
	if (frame.size() < NC_HEADER_SIZE + NC_COMMAND_SIZE)
	{
		log->Error("Current frame does not contain a command");
		return std::nullopt;
	}

	std::string_view cmd = frame.substr(NC_HEADER_SIZE, NC_COMMAND_SIZE);
	std::string_view args = frame.substr(NC_HEADER_SIZE + NC_COMMAND_SIZE);

	std::size_t bytesread = 0;
	std::size_t idx = 0;

	while (bytesread < args.size())
	{
		if (idx >= exargs.size())
		{
			log->Warn("Frame exceeded maximum argument count: {}", exargs.size());
			return std::nullopt;
		}

		std::string_view remaining = args.substr(bytesread);
		if (remaining.size() < NC_FIELD_SIZE)
		{
			log->Warn("Truncated arg length field in frame: Detected size: {}", remaining.size());
			return std::nullopt;
		}

		std::uint32_t len = ReadUInt32(remaining);
		bytesread += NC_FIELD_SIZE;

		if (len > args.size() - bytesread)
		{
			log->Warn("Argument length: {} exceeds remaining frame bytes: {}", len, args.size() - bytesread);
			return std::nullopt;
		}

		exargs[idx++] = args.substr(bytesread, len);
		bytesread += len;
	}

	return ParsedCmd
	{
		.cmdid = cmd,
		.args = std::span<const std::string_view>(exargs.data(), idx)
	};
}

std::uint32_t ParserImpl::ReadUInt32(std::string_view bytes)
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
