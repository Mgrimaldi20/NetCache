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
	using ErrHandlerFn = std::move_only_function<CmdHandlerRetType()>;

	CmdDispatcher(
		std::shared_ptr<Log> log,
		CmdDispatcher::ErrHandlerFn InvalidCmdHandler = {},
		CmdDispatcher::ErrHandlerFn InvalidReqHandler = {},
		CmdDispatcher::ErrHandlerFn InternalErrHandler = {}
	);

	~CmdDispatcher();

	CmdDispatcher &Register(std::string cmdid, CmdDispatcher::CmdHandlerFn HandlerFn);

	template<typename ...Pairs>
		requires Concepts::ValidPairs<std::string, CmdDispatcher::CmdHandlerFn, Pairs...>
	CmdDispatcher &Register(Pairs && ...pairs);

	template<Concepts::ValidPairRange<std::string, CmdDispatcher::CmdHandlerFn> Range>
	CmdDispatcher &Register(Range &&elems);

	CmdDispatcher::CmdHandlerRetType Dispatch(const std::optional<Parser::ParsedCmd> &parsedcmd);

	template<
		Concepts::CTS CmdId,
		Concepts::ValidCallable<CmdDispatcher::CmdHandlerRetType, const Parser::PayloadType> CmdTy,
		typename ...Args
	>
		requires std::constructible_from<CmdTy, Args...>
	static std::pair<std::string, CmdDispatcher::CmdHandlerFn> MakeCmdPair(Args && ...args);

private:
	std::unordered_map<std::string, CmdDispatcher::CmdHandlerFn, StringHash, std::equal_to<>> handlers;

	std::shared_ptr<Log> log;

	CmdDispatcher::ErrHandlerFn InvalidCmdHandler;
	CmdDispatcher::ErrHandlerFn InvalidReqHandler;
	CmdDispatcher::ErrHandlerFn InternalErrHandler;
};

template<typename ...Pairs>
	requires Concepts::ValidPairs<std::string, CmdDispatcher::CmdHandlerFn, Pairs...>
inline CmdDispatcher &CmdDispatcher::Register(Pairs && ...pairs)
{
	(Register(std::get<0>(std::forward<Pairs>(pairs)), std::get<1>(std::forward<Pairs>(pairs))), ...);
	return *this;
}

template<Concepts::ValidPairRange<std::string, CmdDispatcher::CmdHandlerFn> Range>
inline CmdDispatcher &CmdDispatcher::Register(Range &&elems)
{
	for (auto &&elem : std::forward<Range>(elems))
		Register(std::get<0>(std::forward<decltype(elem)>(elem)), std::get<1>(std::forward<decltype(elem)>(elem)));

	return *this;
}

template<
	Concepts::CTS CmdId,
	Concepts::ValidCallable<CmdDispatcher::CmdHandlerRetType, const Parser::PayloadType> CmdTy,
	typename ...Args
>
	requires std::constructible_from<CmdTy, Args...>
inline std::pair<std::string, CmdDispatcher::CmdHandlerFn> CmdDispatcher::MakeCmdPair(Args && ...args)
{
	return
	{
		std::string(CmdId),
		CmdDispatcher::CmdHandlerFn(std::in_place_type<CmdTy>, std::forward<Args>(args)...)
	};
}

#endif
