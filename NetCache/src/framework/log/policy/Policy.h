#ifndef NETCACHE_FRAMEWORK_LOG_POLICY_POLICY_H
#define NETCACHE_FRAMEWORK_LOG_POLICY_POLICY_H

#include <string>
#include <string_view>

#include "framework/log/entry/Entry.h"

/*
* Class: Policy
* An abstract interface that represents a logging policy.
* Policies can be used to control log information, or to query the logger.
* A transformer should continue processing unless false is returned to not write.
* 
*	Transform: Pure virtual function, checks if this policy is applicable, applies the policy
*	GetName: Pure virtual function, get the name of the policy, can be set to anything
*/
class Policy
{
public:
	Policy() = default;
	virtual ~Policy() = default;

	virtual bool Transform(Entry &entry) = 0;
	virtual std::string_view GetName() const = 0;
};

#endif
