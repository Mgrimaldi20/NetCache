#ifndef NETCACHE_FRAMEWORK_LOG_SINK_SINK_H
#define NETCACHE_FRAMEWORK_LOG_SINK_SINK_H

#include <string>
#include <string_view>
#include <memory>
#include <vector>
#include <span>
#include <ranges>

#include "framework/log/entry/Entry.h"
#include "framework/log/policy/Policy.h"

/*
* Class: Sink
* An abstract interface designed to represent a logging destination.
* A sink can be anything, eg. console, file, db, rotating files, etc.
* For text based sinks, the TextSink derived interface can be used.
* 
*	Emit: Concrete function to actually write the log, calls the Write function to transform first
*	Write: Pure virtual function, designed to write an entry to the destination
*	Flush: Pure virtual function, should immediately flush the buffer and write
*	GetName: Pure virtual function, get the name of the sink, can be set to anything
*/
class Sink
{
public:
	Sink(std::vector<std::shared_ptr<Policy>> policies = {});
	virtual ~Sink() = default;

	virtual void Flush() = 0;
	virtual std::string_view GetName() const = 0;

	void Emit(Entry &entry);

	auto GetPolicyConfig() const
	{
		return policies
			| std::views::filter([](const auto &sink) { return sink != nullptr; })
			| std::views::transform([](const auto &policy) { return policy->GetName(); });
	}

protected:
	virtual void Write(const Entry &entry) = 0;

private:
	std::vector<std::shared_ptr<Policy>> policies;
};

#endif
