#ifndef __NETCACHE_FRAMEWORK_CVAR_H__
#define __NETCACHE_FRAMEWORK_CVAR_H__

#include <variant>
#include <string>
#include <shared_mutex>

class Cvar
{
public:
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

#endif
