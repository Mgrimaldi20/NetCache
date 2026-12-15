#include <exception>

#include "CmdDispatcher.h"

CmdDispatcher::CmdDispatcher(
	std::shared_ptr<Log> log,
	CmdDispatcher::ErrHandlerFn InvalidCmdHandler,
	CmdDispatcher::ErrHandlerFn InvalidReqHandler,
	CmdDispatcher::ErrHandlerFn InternalErrHandler
)
	: handlers(),
	log(std::move(log)),
	InvalidCmdHandler(std::move(InvalidCmdHandler)),
	InvalidReqHandler(std::move(InvalidReqHandler)),
	InternalErrHandler(std::move(InternalErrHandler))
{
	this->log->Info("Command Dispatcher started");
}

CmdDispatcher::~CmdDispatcher()
{
	log->Info("Shutting down the Command Dispatcher");
}

CmdDispatcher &CmdDispatcher::Register(std::string cmdid, CmdDispatcher::CmdHandlerFn HandlerFn)
{
	auto [it, inserted] = handlers.insert_or_assign(std::move(cmdid), std::move(HandlerFn));

	const auto id = std::span<const char>(it->first);

	if (inserted)
		log->Info("Registered command with ID: {}", id);

	else
		log->Info("Assigned new command to ID: {}", id);

	return *this;
}

CmdDispatcher::CmdHandlerRetType CmdDispatcher::Dispatch(const std::optional<Parser::ParsedCmd> &parsedcmd)
{
	if (!parsedcmd)
		return InvalidReqHandler ? InvalidReqHandler() : std::nullopt;

	auto handler = handlers.find(parsedcmd->cmdid);

	if (handler == handlers.end())
	{
		const auto id = std::span<const char>(parsedcmd->cmdid);
		log->Warn("Command: \"{}\" does not exist... Cannot execute", id);
		return InvalidCmdHandler ? InvalidCmdHandler() : std::nullopt;
	}

	try
	{
		return handler->second(parsedcmd->args);
	}

	catch (const std::exception &e)
	{
		log->Error("Command dispatcher threw exception during dispatch: {}", e.what());
		return InternalErrHandler ? InternalErrHandler() : std::nullopt;
	}
}
