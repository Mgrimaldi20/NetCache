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

void Cvar::AssertNotVisiting() const
{
	for (auto *curr=active; curr!=nullptr; curr=curr->prev)
	{
		if (curr->owner == this)
			throw std::logic_error(std::string(REC_ERR_MSG));
	}
}

Cvar::VisitGuard::VisitGuard(const Cvar &owner)
	: frame{ &owner, active }
{
	for (auto *curr=active; curr!=nullptr; curr=curr->prev)
	{
		if (curr->owner == &owner)
			throw std::logic_error(std::string(REC_ERR_MSG));
	}

	active = &frame;
}

Cvar::VisitGuard::~VisitGuard()
{
	active = frame.prev;
}
