#ifndef NETCACHE_FRAMEWORK_CMDDISPATCHER_H
#define NETCACHE_FRAMEWORK_CMDDISPATCHER_H

#include <memory>
#include <functional>
#include <string>
#include <vector>
#include <utility>
#include <unordered_map>
#include <optional>
#include <string_view>
#include <concepts>
#include <type_traits>

#include "network/Client.h"

#include "protocol/Parser.h"

#include "Concepts.h"
#include "StringHash.h"
#include "log/Log.h"

/*
* Class: CmdDispatcher
* Responsible for registering user defined commands, and dispatching/calling parsed commands.
* Contains the ParsedCmd struct which is created by the client parser interface.
* A command handler is a function object that can store any type of functor, function, lambda object.
*
*	Register: Registers a command handler within the system by its id, variadics supplied
*	Dispatch: Calls the registered handlers by id, passing in the payload and returning the handlers ret type
*/
class CmdDispatcher
{
public:
	using CmdHandlerRetType = std::optional<std::string>;
	using CmdHandlerFn = std::move_only_function<CmdHandlerRetType(const Parser::PayloadType)>;

	CmdDispatcher(std::shared_ptr<Log> log);
	~CmdDispatcher();

	CmdDispatcher &Register(std::string cmdid, CmdDispatcher::CmdHandlerFn fn);
	void Register(std::vector<std::pair<std::string, CmdDispatcher::CmdHandlerFn>> elems);

	template<Concepts::ValidPair<std::string, CmdDispatcher::CmdHandlerFn> ...Pairs>
	void Register(Pairs && ...pairs);

	CmdDispatcher::CmdHandlerRetType Dispatch(const Parser::ParsedCmd parsedcmd);

	template<
		Concepts::CTS CmdId,
		Concepts::ValidCallable<const Parser::PayloadType, CmdDispatcher::CmdHandlerRetType> CmdTy,
		typename ...Args
	>
	static std::pair<std::string, CmdDispatcher::CmdHandlerFn> MakeCmdPair(Args && ...args);

private:
	std::unordered_map<std::string, CmdDispatcher::CmdHandlerFn, StringHash, std::equal_to<>> handlers;

	std::shared_ptr<Log> log;
};

template<Concepts::ValidPair<std::string, CmdDispatcher::CmdHandlerFn> ...Pairs>
inline void CmdDispatcher::Register(Pairs && ...pairs)
{
	(Register(std::forward<Pairs>(pairs).first, std::forward<Pairs>(pairs).second), ...);
}

template<
	Concepts::CTS CmdId,
	Concepts::ValidCallable<const Parser::PayloadType, CmdDispatcher::CmdHandlerRetType> CmdTy,
	typename ...Args
>
inline std::pair<std::string, CmdDispatcher::CmdHandlerFn> CmdDispatcher::MakeCmdPair(Args && ...args)
{
	if constexpr (std::is_constructible_v<CmdDispatcher::CmdHandlerFn, CmdTy, Args...>)
	{
		auto bound = CmdDispatcher::CmdHandlerFn(std::forward<Args>(args)...);
		return std::make_pair(std::string(CmdId), std::move(bound));
	}

	else
	{
		auto cmd = std::make_unique<CmdTy>(std::forward<Args>(args)...);
		auto bound = [cmd = std::move(cmd)](const Parser::PayloadType &pl)
		{
			return (*cmd)(pl);
		};

		return std::make_pair(std::string(CmdId), std::move(bound));
	}
}

#endif
