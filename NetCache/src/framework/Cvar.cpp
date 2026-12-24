#include "Cvar.h"

Cvar::Cvar(Cvar::CvarValue value, Cvar::Flags flags)
	: value(std::move(value)),
	flags(flags),
	mtx()
{
}

Cvar::Cvar(Cvar &&other) noexcept
	: flags(other.flags)
{
	std::unique_lock lock(other.mtx);
	value = std::move(other.value);
}

Cvar &Cvar::operator=(Cvar &&other) noexcept
{
	if (this != &other)
	{
		std::scoped_lock lock(mtx, other.mtx);

		value = std::move(other.value);
		flags = other.flags;
	}

	return *this;
}

void Cvar::Set(Cvar::CvarValue val)
{
	std::unique_lock lock(mtx);
	value = std::move(val);
}
