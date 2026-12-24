#ifndef NETCACHE_PROTOCOL_PROTOCOLFACTORY_H
#define NETCACHE_PROTOCOL_PROTOCOLFACTORY_H

#include <memory>

#include "Framer.h"
#include "Parser.h"

/*
* Class: ProtocolFactory
* Abstract interface to create the implementations for the Framer and Parser.
* 
*	CreateFramer: Creates a concrete Framer instance
*	CreateParser: Creates a concrete Parser instance
*/
class ProtocolFactory
{
public:
	ProtocolFactory() = default;
	virtual ~ProtocolFactory() = default;

	virtual std::unique_ptr<Framer> CreateFramer() = 0;
	virtual std::unique_ptr<Parser> CreateParser() = 0;
};

#endif
