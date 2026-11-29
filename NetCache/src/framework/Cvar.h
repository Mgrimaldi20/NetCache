#ifndef NETCACHE_FRAMEWORK_CVAR_H
#define NETCACHE_FRAMEWORK_CVAR_H

#include <variant>
#include <string>
#include <shared_mutex>
#include <functional>
#include <expected>
#include <string_view>
#include <cstdint>

#include "Bitmask.h"
#include "Concepts.h"

/*
* Class: Cvar
* Representation of an actual Cvar object created and managed by the CvarSystem, stores its values in a variant.
* Needs to be visited with the custom visitor function to safely get a value from the Cvar object itself.
*
*	Get: Gets the Cvars underlying raw value from the variant storage, or return an error message if not possible
*	Set: Sets the value of the Cvar for use in modifyable config setups
*	Visit: provide visitor lambdas to safely extract a value from the Cvar itself based on type
*/
class Cvar
{
public:
	enum class Flags : std::uint16_t
	{
		None = 0,
		Archive = Bitmask::Bit<Cvar::Flags, 0>(),
		ReadOnly = Bitmask::Bit<Cvar::Flags, 1>()
	};

	using CvarValue = std::variant<bool, int, float, std::string>;

	Cvar(Cvar::CvarValue value, Cvar::Flags flags = Cvar::Flags::None);

	Cvar(const Cvar &) = delete;
	Cvar &operator=(const Cvar &) = delete;

	Cvar(Cvar &&other) noexcept;
	Cvar &operator=(Cvar &&other) noexcept;

	~Cvar() = default;

	void Set(Cvar::CvarValue val);

	template<typename T>
	std::expected<const std::reference_wrapper<const T>, std::string_view> Get() const;

	template<Concepts::ValidVisitor ...Visitor>
	decltype(auto) Visit(Visitor && ...v) const;

private:
	const Cvar::CvarValue &Get() const;

	Cvar::CvarValue value;
	Cvar::Flags flags;

	mutable std::shared_mutex mtx;
};

template<typename T>
std::expected<const std::reference_wrapper<const T>, std::string_view> Cvar::Get() const
{
	if (auto *val = std::get_if<T>(Get()))
		return val;

	return "Unable to get value from Cvar variant: Type mismatch";
}

template<Concepts::ValidVisitor ...Visitor>
inline decltype(auto) Cvar::Visit(Visitor && ...v) const
{
	struct Overloaded : std::decay_t<Visitor>...
	{
		using std::decay_t<Visitor>::operator()...;
	};

	return std::visit(Overloaded{ std::forward<Visitor>(v)... }, Get());
}

template<>
struct Bitmask::EnableBitmaskOperators<Cvar::Flags> : std::true_type {};

#endif
