#include "StacktracePolicy.h"

StacktracePolicy::StacktracePolicy(Entry::Level level)
	: policyname("StacktracePolicy"),
	level(level)
{
}

bool StacktracePolicy::Transform(Entry &entry)
{
	if (entry.level != level)
		return true;

	entry.stacktrace = std::stacktrace::current();
	return true;
}

std::string_view StacktracePolicy::GetName() const
{
	return policyname;
}
