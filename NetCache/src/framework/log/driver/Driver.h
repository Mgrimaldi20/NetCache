#ifndef NETCACHE_FRAMEWORK_LOG_DRIVER_DRIVER_H
#define NETCACHE_FRAMEWORK_LOG_DRIVER_DRIVER_H

#include <memory>
#include <vector>
#include <string>
#include <string_view>
#include <span>
#include <ranges>

#include "framework/Concepts.h"
#include "framework/log/sink/Sink.h"
#include "framework/log/entry/Entry.h"

/*
* Class: Driver
* A wrapper around the different config options that a logger can ingest and use.
* Basically a big configuration wrapper for logging, add sinks and policies.
* Templated constructor to driectly take in the elements to convert them to the collection.
* 
*	Submit: Perform all of the policy application and sink writing applicable
*	GetName: Gets the name of the driver class, mainly for observability
*	GetSinks: Returns a const look into the underlying sinks
*	GetPolicies: Returns a const look into the underlying policies
*/
class Driver
{
public:
	Driver(std::string drivername = {}, std::vector<std::unique_ptr<Sink>> sinks = {});

	template<typename ...Sinks>
		requires Concepts::AllDerivedFrom<Sink, Sinks...>
	Driver(std::string drivername, std::unique_ptr<Sinks> ...sinks);

	~Driver() = default;

	void Submit(Entry &entry);

	std::string_view GetName() const;

	auto GetSinkConfig() const
	{
		return sinks
			| std::views::filter([](const auto &sink) { return sink != nullptr; })
			| std::views::transform([](const auto &sink) -> const Sink & { return *sink; });
	}

private:
	template<typename ...Args>
	static std::vector<std::unique_ptr<Sink>> MakeSinkVector(Args &&... args);

	std::string drivername;
	std::vector<std::unique_ptr<Sink>> sinks;
};

template<typename ...Sinks>
	requires Concepts::AllDerivedFrom<Sink, Sinks...>
inline Driver::Driver(std::string drivername, std::unique_ptr<Sinks> ...sinks)
	: Driver(std::move(drivername), MakeSinkVector(std::move(sinks)...))
{
}

template<typename ...Args>
inline std::vector<std::unique_ptr<Sink>> Driver::MakeSinkVector(Args && ...args)
{
	std::vector<std::unique_ptr<Sink>> res;
	res.reserve(sizeof...(Args));

	(res.emplace_back(std::forward<Args>(args)), ...);

	return res;
}

#endif
