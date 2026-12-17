#ifndef NETCACHE_APPLICATION_PROTOCOL_PARSERIMPL_H
#define NETCACHE_APPLICATION_PROTOCOL_PARSERIMPL_H

#include <array>

#include "framework/log/Log.h"

#include "protocol/Parser.h"

/*
* Class: ParserImpl
* Implementation of the Parser interface to breaks up parts of the message into logical components, params, etc.
*
*	Parse: Breaks up the message into a parsed command, returns the command ID with an args list
*/
class ParserImpl : public Parser
{
public:
	ParserImpl(std::shared_ptr<Log> log);
	virtual ~ParserImpl();

	std::optional<Parser::ParsedCmd> Parse(std::string_view frame) override final;

private:
	static constexpr std::size_t NC_HEADER_SIZE = 7;
	static constexpr std::size_t NC_COMMAND_SIZE = 1;
	static constexpr std::size_t NC_MAX_ARGS = 256;
	static constexpr std::size_t NC_FIELD_SIZE = sizeof(std::uint32_t);

	static std::uint32_t ReadUInt32(std::string_view bytes);

	std::shared_ptr<Log> log;

	std::array<std::string_view, NC_MAX_ARGS> exargs;
};

#endif
