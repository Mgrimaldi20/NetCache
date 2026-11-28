#ifndef NETCACHE_FRAMEWORK_CMDCONCEPTS_H
#define NETCACHE_FRAMEWORK_CMDCONCEPTS_H

#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <algorithm>
#include <type_traits>
#include <functional>

namespace CmdConcepts
{
	using ValidReturnType = std::optional<std::string>;

	template<typename T>
	concept ValidPair = requires (T t)
	{
		t.first;
		t.second;
	};

	template<typename T>
	concept ValidCallable = std::invocable<T, const Parser::PayloadType> &&
		requires(T &&t, const Parser::PayloadType pl)
	{
		{ std::invoke(std::forward<T>(t), pl) } -> std::convertible_to<ValidReturnType>;
	};

	template<std::size_t N>
	struct CTS
	{
		constexpr CTS(const char(&str)[N])
		{
			std::copy_n(str, N, data);
		}

		constexpr operator std::string_view() const
		{
			return { data, N - 1 };
		}

		char data[N]{};
	};
}

#endif
