#ifndef __NETCACHE_FRAMEWORK_CVAR_H__
#define __NETCACHE_FRAMEWORK_CVAR_H__

#include <variant>
#include <string>
#include <shared_mutex>

#include "Bitmask.h"

using namespace Bitmask;

class Cvar
{
public:
	enum class Flags;

	template<typename ...Ts> struct Overloaded : Ts... { using Ts::operator()...; };

	using CvarValue = std::variant<bool, int, float, std::string>;

	Cvar(Cvar::CvarValue value);
	~Cvar() = default;

	const Cvar::CvarValue &Get() const;
	void Set(Cvar::CvarValue val);

	template<typename T>
	const T &Get() const;

	template<typename ...Visitor>
	decltype(auto) Visit(Visitor && ...v) const;

private:
	CvarValue value;
	mutable std::shared_mutex mtx;
};

template<typename T>
const T &Cvar::Get() const
{
	return std::get<T>(Get());
}

template<typename ...Visitor>
inline decltype(auto) Cvar::Visit(Visitor && ...v) const
{
	std::shared_lock lock(mtx);
	return std::visit(Cvar::Overloaded{ std::forward<Visitor>(v)... }, value);
}

template<>
struct Bitmask::EnableBitmaskOperators<Cvar::Flags> : std::true_type {};

enum class Cvar::Flags : std::uint16_t
{
	None = 0,
	Archive = Bitmask::Bit<Cvar::Flags, 0>(),
	ReadOnly = Bitmask::Bit<Cvar::Flags, 1>()
};

#endif
