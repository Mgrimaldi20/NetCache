#include "Cvar.h"

Cvar::Cvar(Cvar::CvarValue value, Cvar::Flags flags)
	: value(std::move(value)),
	flags(flags),
	mtx()
{
}

Cvar::Cvar(Cvar &&other) noexcept
{
	std::unique_lock lock(other.mtx);
	value = std::move(other.value);
	flags = std::move(other.flags);
}

Cvar &Cvar::operator=(Cvar &&other) noexcept
{
	if (this != &other)
	{
		std::scoped_lock lock(mtx, other.mtx);
		value = std::move(other.value);
		flags = std::move(other.flags);
	}

	return *this;
}

void Cvar::Set(Cvar::CvarValue val)
{
	std::unique_lock lock(mtx);
	value = std::move(val);
}

const Cvar::CvarValue &Cvar::Get() const
{
	std::shared_lock lock(mtx);
	return value;
}
