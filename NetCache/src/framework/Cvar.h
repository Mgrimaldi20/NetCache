#ifndef __NETCACHE_FRAMEWORK_CVAR_H__
#define __NETCACHE_FRAMEWORK_CVAR_H__

#include <variant>
#include <string>
#include <shared_mutex>
#include <concepts>
#include <functional>
#include <expected>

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
	const T &Get() const;

	template<typename ...Visitor>
		requires (std::is_class_v<std::decay_t<Visitor>> && ...) && (!std::is_final_v<std::decay_t<Visitor>> && ...)
	decltype(auto) Visit(Visitor && ...v) const;

private:
	Cvar::CvarValue value;
	Cvar::Flags flags;

	mutable std::shared_mutex mtx;
};

template<typename T>
const T &Cvar::Get() const
{
	return std::get<T>(Get());
}

template<typename ...Visitor>
	requires (std::is_class_v<std::decay_t<Visitor>> && ...) && (!std::is_final_v<std::decay_t<Visitor>> && ...)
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
