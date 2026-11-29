#ifndef NETCACHE_FRAMEWORK_CONCEPTS_H
#define NETCACHE_FRAMEWORK_CONCEPTS_H

#include <concepts>
#include <optional>
#include <string>
#include <string_view>
#include <algorithm>
#include <type_traits>
#include <functional>

namespace Concepts
{
	template <typename T, typename F, typename S>
	concept MemberPair = requires(T &&t)
	{
		{ std::forward<T>(t).first } -> std::convertible_to<F>;
		{ std::forward<T>(t).second } -> std::convertible_to<S>;
	};

	template <typename T, typename F, typename S>
	concept TuplePair = requires(T &&t)
	{
		typename std::tuple_size<std::remove_cvref_t<T>>::type;
		requires std::tuple_size_v<std::remove_cvref_t<T>> == 2;
		{ std::get<0>(std::forward<T>(t)) } -> std::convertible_to<F>;
		{ std::get<1>(std::forward<T>(t)) } -> std::convertible_to<S>;
	};

	template <typename T, typename F, typename S>
	concept ValidPair = TuplePair<T, F, S> || MemberPair<T, F, S>;

	template<typename F, typename S, typename ...Ts>
	concept ValidPairs = (sizeof...(Ts) > 0 && sizeof...(Ts) <= 2) && (ValidPair<Ts, F, S> && ...);

	template<typename T, typename F, typename S>
	concept ValidPairRange = std::ranges::input_range<T> && ValidPair<std::ranges::range_reference_t<T>, F, S>;

	template<typename ...Visitor>
	concept ValidVisitor =
		(std::is_class_v<std::decay_t<Visitor>> && ...) &&
		(!std::is_final_v<std::decay_t<Visitor>> && ...);

	template<typename T, typename ...Args>
	concept ValidCtorArgs =
		(sizeof...(Args) > 0) &&
		std::constructible_from<T, Args...> &&
		(!(sizeof...(Args) == 1 && (std::same_as<std::remove_cvref_t<Args>, T> && ...)));

	template<typename T, typename Pl, typename Rt>
	concept ValidCallable = std::invocable<T, Pl> && requires(T &&t, Pl &&pl)
	{
		{ std::invoke(std::forward<T>(t), std::forward<Pl>(pl)) } -> std::convertible_to<Rt>;
	};

	template<typename T>
	concept ValidUIntType = std::unsigned_integral<T>;

	template<typename T>
	concept ValidUIntUnderlyingType = std::is_enum_v<T> && ValidUIntType<std::underlying_type_t<T>>;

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
