#ifndef NETCACHE_APPLICATION_CMD_CMD_H
#define NETCACHE_APPLICATION_CMD_CMD_H

#ifndef NETCACHE_VERSION
#define NETCACHE_VERSION 1
#warning "NetCahce version not defined"
#endif

#include <utility>
#include <functional>

#include "framework/CmdDispatcher.h"

#include "application/cache/Cache.h"

/*
* Class: Cmd
* An abstract representation of a command handler, keeps a pointer to a KVStore.
*
*	operator(): Calls the handler and returns a response for the specified command
*/
class Cmd
{
public:
	Cmd(Cache &cache)
		: cache(cache)
	{
	}

	virtual ~Cmd() = default;

	virtual CmdDispatcher::CmdHandlerRetType operator()(const Parser::PayloadType pl) = 0;

protected:
	std::reference_wrapper<Cache> cache;
};

#endif
