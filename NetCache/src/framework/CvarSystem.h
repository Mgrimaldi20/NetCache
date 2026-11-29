#ifndef NETCACHE_FRAMEWORK_CVARSYSTEM_H
#define NETCACHE_FRAMEWORK_CVARSYSTEM_H

#include <iostream>
#include <memory>
#include <unordered_map>
#include <string>
#include <functional>
#include <filesystem>
#include <utility>
#include <charconv>
#include <string_view>
#include <optional>
#include <shared_mutex>
#include <concepts>
#include <initializer_list>
#include <ranges>

#include "Cvar.h"
#include "Concepts.h"
#include "StringHash.h"
#include "log/Log.h"

/*
* Class: CvarSystem
* Responsible for registering configuration variables sourced from the created resource .cfg file.
* The file is loaded from the specified full file path and has two modes of operation.
* The default with no strict file checks, a new file will be created and written to for runtime Cvar operation.
* With strict file checks, the config file must exist first, and will never be overwritten, no runtime Cvars.
*
*	Register: Registers a Cvar with its name and associated value, or as multiple pairs, variadics included
*	Fetch: Grabs a const reference to a Cvar value from the Cvar system, it can only be retrieved, not changed
*/
class CvarSystem
{
public:
	CvarSystem(std::filesystem::path fullpath, std::shared_ptr<Log> log, bool cvarmode = true);
	~CvarSystem();

	CvarSystem &Register(std::string name, Cvar defvalue);

	template<typename ...Args>
		requires Concepts::ValidCtorArgs<Cvar, Args...>
	CvarSystem &Register(std::string name, Args && ...args);

	template<typename ...Pairs>
		requires Concepts::ValidPairs<std::string, Cvar, Pairs...>
	CvarSystem &Register(Pairs && ...pairs);

	template<Concepts::ValidPairRange<std::string, Cvar> Range>
	CvarSystem &Register(Range &&elems);

	std::optional<std::reference_wrapper<const Cvar>> Fetch(std::string_view name);

private:
	void Deserialize(std::istream &istrm);
	void Serialize(std::ostream &ostrm) const;

	std::unordered_map<std::string, Cvar, StringHash, std::equal_to<>> cvars;

	mutable std::shared_mutex mtx;

	std::filesystem::path fullpath;
	std::shared_ptr<Log> log;

	bool cvarmode;
};

template<typename ...Args>
	requires Concepts::ValidCtorArgs<Cvar, Args...>
inline CvarSystem &CvarSystem::Register(std::string name, Args && ...args)
{
	return Register(std::move(name), Cvar{ std::forward<Args>(args)... });
}

template<typename ...Pairs>
	requires Concepts::ValidPairs<std::string, Cvar, Pairs...>
inline CvarSystem &CvarSystem::Register(Pairs && ...pairs)
{
	(Register(std::get<0>(std::forward<Pairs>(pairs)), std::get<1>(std::forward<Pairs>(pairs))), ...);
	return *this;
}

template<Concepts::ValidPairRange<std::string, Cvar> Range>
inline CvarSystem &CvarSystem::Register(Range &&elems)
{
	for (auto &&elem : std::forward<Range>(elems))
		Register(std::get<0>(std::forward<decltype(elem)>(elem)), std::get<1>(std::forward<decltype(elem)>(elem)));

	return *this;
}

#endif
