#include "CmdDispatcher.h"

CmdDispatcher::CmdDispatcher(std::shared_ptr<Log> log)
	: handlers(),
	log(log)
{
	log->Info("Command Dispatcher started");
}

CmdDispatcher::~CmdDispatcher()
{
	log->Info("Shutting down the Command Dispatcher");
}

CmdDispatcher &CmdDispatcher::Register(std::string cmdid, CmdDispatcher::CmdHandlerFn fn)
{
	auto [it, inserted] = handlers.insert_or_assign(std::move(cmdid), std::move(fn));

	const auto id = std::span<const char>(it->first);

	if (inserted)
		log->Info("Registered command with ID: {}", id);

	else
		log->Info("Assigned new command to ID: {}", id);

	return *this;
}

void CmdDispatcher::Register(std::vector<std::pair<std::string, CmdDispatcher::CmdHandlerFn>> elems)
{
	for (auto &[key, val] : elems)
		Register(std::move(key), std::move(val));
}

CmdDispatcher::CmdHandlerRetType CmdDispatcher::Dispatch(const Parser::ParsedCmd parsedcmd)
{
	auto handler = handlers.find(parsedcmd.cmdid);

	if (handler == handlers.end())
	{
		const auto id = std::span<const char>(parsedcmd.cmdid);
		log->Warn("Command: \"{}\" does not exist... Cannot execute", id);
		return std::nullopt;
	}

	return handler->second(parsedcmd.args);
}
