#ifndef NETCACHE_PROTOCOL_PROTOCOLFACTORY_H
#define NETCACHE_PROTOCOL_PROTOCOLFACTORY_H

#include <memory>

#include "Framer.h"
#include "Parser.h"

class ProtocolFactory
{
public:
	ProtocolFactory() = default;
	virtual ~ProtocolFactory() = default;

	virtual std::unique_ptr<Framer> CreateFramer() = 0;
	virtual std::unique_ptr<Parser> CreateParser() = 0;
};

#endif
