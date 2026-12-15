#include "application/protocol/Response.h"

#include "GetCmd.h"

GetCmd::GetCmd(Cache &cache)
	: Cmd(cache)
{
}

CmdDispatcher::CmdHandlerRetType GetCmd::operator()(const Parser::PayloadType pl)
{
	CmdDispatcher::CmdHandlerRetType ret = cache.get().Get(pl[0]);

	if (!ret)
		return Response().Status(Response::StatusCode::NotFound).Build();

	return Response().Status(Response::StatusCode::Ok).Payload(*ret).Build();
}
