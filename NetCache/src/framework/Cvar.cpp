#include "Cvar.h"

Cvar::Cvar(Cvar::CvarValue value)
	: value(std::move(value)),
	mtx()
{
}

const Cvar::CvarValue &Cvar::Get() const
{
	std::shared_lock lock(mtx);
	return value;
}

void Cvar::Set(Cvar::CvarValue val)
{
	std::unique_lock lock(mtx);
	value = std::move(val);
}
