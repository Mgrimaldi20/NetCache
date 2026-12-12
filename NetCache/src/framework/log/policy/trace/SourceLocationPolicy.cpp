#include "SourceLocationPolicy.h"

SourceLocationPolicy::SourceLocationPolicy(Entry::Level level)
	: policyname("SourceLocationPolicy"),
	level(level)
{
}

bool SourceLocationPolicy::Transform(Entry &entry)
{
	if (entry.level == level)
		return true;

	entry.location.reset();
	return true;
}

std::string_view SourceLocationPolicy::GetName() const
{
	return policyname;
}
