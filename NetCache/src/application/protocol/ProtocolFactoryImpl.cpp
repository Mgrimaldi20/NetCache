#include "FramerImpl.h"
#include "ParserImpl.h"

#include "ProtocolFactoryImpl.h"

ProtocolFactoryImpl::ProtocolFactoryImpl(std::shared_ptr<Log> log)
	: log(std::move(log))
{
	this->log->Info("Protocol Factory for NetCache started");
}

ProtocolFactoryImpl::~ProtocolFactoryImpl()
{
	log->Info("Shutting down the Protocol Factory for NetCache");
}

std::unique_ptr<Framer> ProtocolFactoryImpl::CreateFramer()
{
	return std::make_unique<FramerImpl>(log);
}

std::unique_ptr<Parser> ProtocolFactoryImpl::CreateParser()
{
	return std::make_unique<ParserImpl>(log);
}
