#include "Response.h"

Response::Response()
	: protoname("NC"),
	version(NETCACHE_VERSION),
	remaininglen(0),
	status(Response::StatusCode::Ok),
	payload()
{
}

Response &Response::ProtocolName(std::string pname) &
{
	this->protoname = std::move(pname);
	return *this;
}

Response &&Response::ProtocolName(std::string pname) &&
{
	this->protoname = std::move(pname);
	return std::move(*this);
}

Response &Response::Version(std::uint8_t ver) &
{
	this->version = ver;
	return *this;
}

Response &&Response::Version(std::uint8_t ver) &&
{
	this->version = ver;
	return std::move(*this);
}

Response &Response::RemainingLength(std::uint32_t rlen) &
{
	this->remaininglen = rlen;
	return *this;
}

Response &&Response::RemainingLength(std::uint32_t rlen) &&
{
	this->remaininglen = rlen;
	return std::move(*this);
}

Response &Response::Status(Response::StatusCode sc) &
{
	this->status = sc;
	return *this;
}

Response &&Response::Status(Response::StatusCode sc) &&
{
	this->status = sc;
	return std::move(*this);
}

Response &Response::Payload(std::string pl) &
{
	this->payload = std::move(pl);
	return *this;
}

Response &&Response::Payload(std::string pl) &&
{
	this->payload = std::move(pl);
	return std::move(*this);
}

std::string Response::Build() &&
{
	const std::uint32_t payloadlen = static_cast<std::uint32_t>(payload.size());
	remaininglen = sizeof(status) + payloadlen;

	const std::size_t msglen =
		protoname.size() +
		sizeof(version) +
		sizeof(remaininglen) +
		sizeof(status) +
		payloadlen;

	std::string message;
	message.reserve(msglen);

	message += protoname;

	WriteUInt(message, version);	
	WriteUInt(message, remaininglen);
	WriteUInt(message, status);

	message += payload;

	return message;
}
