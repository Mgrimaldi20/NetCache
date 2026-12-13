#include "application/protocol/Response.h"

#include "DelCmd.h"

DelCmd::DelCmd(Cache &cache)
	: Cmd(cache)
{
}

CmdDispatcher::CmdHandlerRetType DelCmd::operator()(const Parser::PayloadType pl)
{
	bool res = cache.get().Del(pl[0]);

	if (!res)
	{
		return Response()
			.ProtocolName("NC")
			.Version(1)
			.RemainingLength(sizeof(Response::StatusCode))
			.Status(Response::StatusCode::InternalError)
			.Build();
	}

	return Response()
		.ProtocolName("NC")
		.Version(1)
		.RemainingLength(sizeof(Response::StatusCode))
		.Status(Response::StatusCode::Ok)
		.Build();
}
