#ifndef NETCACHE_FRAMEWORK_CVARCONCEPTS_H
#define NETCACHE_FRAMEWORK_CVARCONCEPTS_H

#include <concepts>
#include <string>

namespace CvarConcepts
{
	template<typename ...Visitor>
	concept ValidVisitor =
		(std::is_class_v<std::decay_t<Visitor>> && ...) &&
		(!std::is_final_v<std::decay_t<Visitor>> && ...);

	template<typename T, typename V>
	concept ValidPair = requires (T &&t)
	{
		{ std::forward<T>(t).first } -> std::convertible_to<std::string>;
		{ std::forward<T>(t).second } -> std::convertible_to<V>;
	};

	template<typename T, typename V>
	concept ValidPairRange = std::ranges::input_range<T> && ValidPair<std::ranges::range_reference_t<T>, V>;

	template<typename ...Args, typename V>
	concept ValidCvarCtorArgs =
		(sizeof...(Args) > 0) &&
		std::constructible_from<V, Args...> &&
		(!(sizeof...(Args) == 1 && (std::same_as<std::remove_cvref_t<Args>, V> && ...)));
}

#endif
