#ifndef NETCACHE_FRAMEWORK_LOG_SINK_CONSOLE_CONSOLESINK_H
#define NETCACHE_FRAMEWORK_LOG_SINK_CONSOLE_CONSOLESINK_H

#include "framework/log/formatter/text/TextFormatter.h"
#include "framework/log/sink/Sink.h"

/*
* Class: ConsoleSink
* An implementation of the Sink interface to write a log entry to stdout.
* 
*	Write: Writes a formatted log entry to the console
*	Flush: Immediately writes to the console instead of buffering
*	GetName: Gets the name of the stdout Sink
*	SetFormatter: Sets the internal formatter to a newly defined one
*/
class ConsoleSink : public Sink
{
public:
	ConsoleSink(std::unique_ptr<TextFormatter> formatter = {}, std::vector<std::shared_ptr<Policy>> policies = {});
	virtual ~ConsoleSink() = default;

	void Flush() override final;
	std::string_view GetName() const override final;

protected:
	void Write(const Entry &entry) override final;

private:
	std::string sinkname;
	std::unique_ptr<TextFormatter> formatter;
};

#endif
