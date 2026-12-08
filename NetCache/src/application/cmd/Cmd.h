#ifndef NETCACHE_APPLICATION_CMD_CMD_H
#define NETCACHE_APPLICATION_CMD_CMD_H

#include <memory>
#include <utility>

#include "framework/CmdDispatcher.h"

#include "application/KVStore.h"

/*
* Class: Cmd
* An abstract representation of a command handler, keeps a pointer to a KVStore.
*
*	operator(): Calls the handler and returns a response for the specified command
*/
class Cmd
{
public:
	Cmd(std::shared_ptr<KVStore> kvstore)
		: kvstore(std::move(kvstore))
	{
	}

	virtual ~Cmd() = default;

	virtual CmdDispatcher::CmdHandlerRetType operator()(const Parser::PayloadType pl) = 0;

protected:
	std::shared_ptr<KVStore> kvstore;
};

#endif
