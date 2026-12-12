#ifndef NETCACHE_FRAMEWORK_LOG_POLICY_TRACE_SOURCELOCATIONPOLICY_H
#define NETCACHE_FRAMEWORK_LOG_POLICY_TRACE_SOURCELOCATIONPOLICY_H

#include "framework/log/entry/Entry.h"
#include "framework/log/policy/Policy.h"

/*
* Class: SourceLocationPolicy
* Checks the log level, if its the same as the level set, then grab the source location.
*
*	Transform: Gets the current source location if applicable and returns true if further steps are needed
*	GetName: Returns the name of the policy
*/
class SourceLocationPolicy : public Policy
{
public:
	SourceLocationPolicy(Entry::Level level);
	virtual ~SourceLocationPolicy() = default;

	bool Transform(Entry &entry) override final;
	std::string_view GetName() const override final;

private:
	std::string policyname;

	Entry::Level level;
};

#endif
