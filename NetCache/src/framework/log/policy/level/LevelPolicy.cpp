#include <utility>

#include "LevelPolicy.h"

LevelPolicy::LevelPolicy(Entry::Level level)
	: policyname("LevelPolicy"),
	level(level)
{
}

bool LevelPolicy::Transform(Entry &entry)
{
	if (std::to_underlying(entry.level) >= std::to_underlying(level))
		return true;

	return false;
}

std::string_view LevelPolicy::GetName() const
{
	return policyname;
}
