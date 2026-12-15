#include "application/protocol/Response.h"

#include "SetCmd.h"

SetCmd::SetCmd(Cache &cache)
	: Cmd(cache)
{
}

CmdDispatcher::CmdHandlerRetType SetCmd::operator()(const Parser::PayloadType pl)
{
	KVStore::SetResult res = cache.get().Set(pl[0], pl[1]);

	if (res == KVStore::SetResult::Inserted || res == KVStore::SetResult::Updated)
		return Response().Status(Response::StatusCode::Ok).Build();

	return Response().Status(Response::StatusCode::InternalError).Build();
}
