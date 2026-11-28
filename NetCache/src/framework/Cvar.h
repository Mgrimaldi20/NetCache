#ifndef NETCACHE_FRAMEWORK_CVAR_H
#define NETCACHE_FRAMEWORK_CVAR_H

#include <variant>
#include <string>
#include <shared_mutex>
#include <functional>
#include <expected>
#include <string_view>

#include "CvarConcepts.h"
#include "Bitmask.h"

class Cvar
{
public:
	enum class Flags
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

	const Cvar::CvarValue &Get() const;
	void Set(Cvar::CvarValue val);

	template<typename T>
	std::expected<const std::reference_wrapper<const T>, std::string_view> Get() const;

	template<CvarConcepts::ValidVisitor ...Visitor>
	decltype(auto) Visit(Visitor && ...v) const;

private:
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

template<CvarConcepts::ValidVisitor ...Visitor>
inline decltype(auto) Cvar::Visit(Visitor && ...v) const
{
	struct Overloaded : std::decay_t<Visitor>...
	{
		using std::decay_t<Visitor>::operator()...;
	};

	std::shared_lock lock(mtx);
	return std::visit(Overloaded{ std::forward<Visitor>(v)... }, value);
}

template<>
struct Bitmask::EnableBitmaskOperators<Cvar::Flags> : std::true_type {};

#endif
