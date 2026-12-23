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
	/*
	* Matches structs and struct like constructs with public .first and .second members
	* 
	* T: Type to check
	* F: Target type of .first
	* S: Target type of .second
	*/
	template <typename T, typename F, typename S>
	concept MemberPair = requires(T &&t)
	{
		{ std::forward<T>(t).first } -> std::convertible_to<F>;
		{ std::forward<T>(t).second } -> std::convertible_to<S>;
	};

	/*
	* Matches any other 2 element types that have a standard tupal size implementation
	* 
	* T: Type to check
	* F: Target type of .first
	* S: Target type of .second
	*/
	template <typename T, typename F, typename S>
	concept TuplePair = requires(T &&t)
	{
		typename std::tuple_size<std::remove_cvref_t<T>>::type;
		requires std::tuple_size_v<std::remove_cvref_t<T>> == 2;
		{ std::get<0>(std::forward<T>(t)) } -> std::convertible_to<F>;
		{ std::get<1>(std::forward<T>(t)) } -> std::convertible_to<S>;
	};

	/*
	* Matches any pair like type, accepts any 2 public member type, or any 2 element types.
	* Combining the MemberPair and TuplePair checks into one convenience check
	* 
	* T: Type to check
	* F: Target type of .first
	* S: Target type of .second
	*/
	template <typename T, typename F, typename S>
	concept ValidPair = TuplePair<T, F, S> || MemberPair<T, F, S>;

	/*
	* Matches any non empty variadic parameter set matches the type checks.
	* Needs to be expanded using fold expressions
	*
	* ...Ts: Type to check
	* F: Target type of .first
	* S: Target type of .second
	*/
	template<typename F, typename S, typename ...Ts>
	concept ValidPairs = (sizeof...(Ts) > 0) && (ValidPair<Ts, F, S> && ...);

	/*
	* Matches any non empty variadic parameter set matches the pair condition of valid pairs.
	* Will match any range based container storing a range of pair types.
	* Needs to be checked in a loop and expanded with fold expressions
	* 
	* T: Type to check
	* F: Target type of .first
	* S: Target type of .second
	*/
	template<typename T, typename F, typename S>
	concept ValidPairRange = std::ranges::input_range<T> && ValidPair<std::ranges::range_reference_t<T>, F, S>;

	/*
	* Matches that a visitors lambda functions passed to the visit function match the underlying variant types
	* 
	* ...Visitor: The passed in lambda visitor functions to visit each type
	*/
	template<typename ...Visitor>
	concept ValidVisitor =
		(std::is_class_v<std::decay_t<Visitor>> && ...) &&
		(!std::is_final_v<std::decay_t<Visitor>> && ...);

	/*
	* Ensures that a factory functions parsed arguments match the constructor of the object it will create
	* 
	* T: The underlying object which the function will create
	* ...Args: The args to be passed into the constructor
	*/
	template<typename T, typename ...Args>
	concept ValidCtorArgs =
		(sizeof...(Args) > 0) &&
		std::constructible_from<T, Args...> &&
		(!(sizeof...(Args) == 1 && (std::same_as<std::remove_cvref_t<Args>, T> && ...)));

	/*
	* Matches any callable (lambda, function ptr, functor, etc...) that accepts Rt and returns Pl
	* 
	* T: The callable to match
	* Pl: The function parameter
	* Rt: The return type
	*/
	template<typename T, typename Rt, typename ...Pl>
	concept ValidCallable = std::invocable<T, Pl...> && requires(T &&t, Pl && ...pl)
	{
		{ std::invoke(std::forward<T>(t), std::forward<Pl>(pl)...) } -> std::convertible_to<Rt>;
	};

	/*
	* Ensures that a type passed in is convertable to any unsigned integer
	* 
	* T: The type passed in for checking
	*/
	template<typename T>
	concept ValidUIntType = std::unsigned_integral<T>;

	/*
	* Ensures that an enum class or any other underlying structures type is a valud unsigned integer type
	* 
	* T: The type passed in for checking
	*/
	template<typename T>
	concept ValidUIntUnderlyingType = std::is_enum_v<T> && ValidUIntType<std::underlying_type_t<T>>;

	/*
	* Ensures that a type passed in is derived from a base type
	* 
	* T: The type to check
	* Base: The base type to check against
	*/
	template<typename T, typename Base>
	concept DerivedFrom = std::derived_from<T, Base>;

	/*
	* Ensures that a collection of types passed in a container is derived from the base tpye
	* 
	* Base: The base type to check against
	* Ts: The collection of types to check
	*/
	template<typename Base, typename ...Ts>
	concept AllDerivedFrom = (sizeof...(Ts) > 0) && (DerivedFrom<Ts, Base> && ...);
}

#endif
