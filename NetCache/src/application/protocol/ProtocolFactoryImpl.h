#ifndef NETCACHE_APPLICATION_PROTOCOL_PROTOCOLFACTORY_H
#define NETCACHE_APPLICATION_PROTOCOL_PROTOCOLFACTORY_H

#include <memory>

#include "framework/log/Log.h"

#include "protocol/ProtocolFactory.h"

class ProtocolFactoryImpl : public ProtocolFactory
{
public:
	ProtocolFactoryImpl(std::shared_ptr<Log> log);
	virtual ~ProtocolFactoryImpl();

	std::unique_ptr<Framer> CreateFramer() override final;
	std::unique_ptr<Parser> CreateParser() override final;

private:
	std::shared_ptr<Log> log;
};

#endif
