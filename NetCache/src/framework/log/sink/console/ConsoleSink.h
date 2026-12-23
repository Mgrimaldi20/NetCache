#ifndef NETCACHE_FRAMEWORK_LOG_SINK_CONSOLE_CONSOLESINK_H
#define NETCACHE_FRAMEWORK_LOG_SINK_CONSOLE_CONSOLESINK_H

#include "framework/Concepts.h"
#include "framework/log/formatter/text/TextFormatter.h"
#include "framework/log/sink/Sink.h"

/*
* Class: ConsoleSink
* An implementation of the Sink interface to write a log entry to stdout.
* 
*	Flush: Immediately writes to the console instead of buffering
*	GetName: Gets the name of the stdout Sink
*/
class ConsoleSink : public Sink
{
public:
	ConsoleSink(std::unique_ptr<TextFormatter> formatter = {}, std::vector<std::shared_ptr<Policy>> policies = {});

	template<typename ...Policies>
		requires Concepts::AllDerivedFrom<Policy, Policies...>
	ConsoleSink(
		std::unique_ptr<TextFormatter> formatter,
		std::shared_ptr<Policies> ...policies
	);

	virtual ~ConsoleSink() = default;

	void Flush() override final;
	std::string_view GetName() const override final;

protected:
	void Write(const Entry &entry) override final;

private:
	std::string sinkname;
	std::unique_ptr<TextFormatter> formatter;
};

template<typename ...Policies>
	requires Concepts::AllDerivedFrom<Policy, Policies...>
inline ConsoleSink::ConsoleSink(std::unique_ptr<TextFormatter> formatter, std::shared_ptr<Policies> ...policies)
	: ConsoleSink(
		std::move(formatter),
		[&]
		{
			std::vector<std::shared_ptr<Policy>> res;
			res.reserve(sizeof...(Policies));

			(res.emplace_back(std::move(policies)), ...);

			return res;
		}()
	)
{
}

#endif
