#include "application/protocol/Response.h"

#include "DelCmd.h"

DelCmd::DelCmd(Cache &cache)
	: Cmd(cache)
{
}

CmdDispatcher::CmdHandlerRetType DelCmd::operator()(const Parser::PayloadType pl)
{
	bool deleted = cache.get().Del(pl[0]);
	return Response().Status(deleted ? Response::StatusCode::Ok : Response::StatusCode::NotFound).Build();
}
