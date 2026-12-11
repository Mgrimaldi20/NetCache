#ifndef NETCACHE_APPLICATION_PROTOCOL_RESPONSE_H
#define NETCACHE_APPLICATION_PROTOCOL_RESPONSE_H

#include <string>
#include <cstdint>
#include <concepts>
#include <type_traits>
#include <bit>

#include "framework/Concepts.h"

/*
* Class: Response
* Represents a command response, will get built as a complex object for whichever fields are required.
* All data is and should be moved into the response payload fields to avoid copying.
*
*	ProtocolName: Sets the protocol name in the response
*	Version: Sets the protocol version which this response is for
*	RemainingLength: Sets the remaining length of the response payload not inclusive of this field
*	Status: Set the responses status code to indicate the success or fail reason
*	Payload: Set the actual response data to be consumed
*	Build: Builds and moves out the fully built response bytes
*/
class Response
{
public:
	enum class StatusCode : std::uint8_t
	{
		Ok = 0x00,
		NotFound = 0x01,
		InvalidRequest = 0x02,
		InvalidCommand = 0x03,
		InternalError = 0x04
	};

	Response() = default;
	~Response() = default;

	Response &ProtocolName(std::string pname) &;
	Response &&ProtocolName(std::string pname) &&;

	Response &Version(std::uint8_t ver) &;
	Response &&Version(std::uint8_t ver) &&;

	Response &RemainingLength(std::uint32_t rlen) &;
	Response &&RemainingLength(std::uint32_t rlen) &&;

	Response &Status(Response::StatusCode sc) &;
	Response &&Status(Response::StatusCode sc) &&;

	Response &Payload(std::string pl) &;
	Response &&Payload(std::string pl) &&;

	std::string Build() & = delete;
	std::string Build() &&;

private:
	template<Concepts::ValidUIntType T>
	static void WriteUInt(std::string &buffer, T value);

	template<Concepts::ValidUIntUnderlyingType T>
	static void WriteUInt(std::string &buffer, T value);

	std::string protoname;
	std::uint8_t version;
	std::uint32_t remaininglen;
	Response::StatusCode status;
	std::string payload;
};

template<Concepts::ValidUIntType T>
inline void Response::WriteUInt(std::string &buffer, T value)
{
	constexpr std::size_t VAL_SIZE = sizeof(value);

	if constexpr (VAL_SIZE > 1 && std::endian::native == std::endian::little)
		value = std::byteswap(value);

	const std::size_t oldsize = buffer.size();

	buffer.resize_and_overwrite(oldsize + VAL_SIZE, [&](char *buf, std::size_t count)
	{
		std::construct_at(reinterpret_cast<decltype(value) *>(buf + oldsize), value);
		return count;
	});
}

template<Concepts::ValidUIntUnderlyingType T>
inline void Response::WriteUInt(std::string &buffer, T value)
{
	return WriteUInt(buffer, static_cast<std::underlying_type_t<T>>(value));
}

#endif
