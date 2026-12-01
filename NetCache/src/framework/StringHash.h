#ifndef NETCACHE_FRAMEWORK_STRINGHASH_H
#define NETCACHE_FRAMEWORK_STRINGHASH_H

#include <string>
#include <string_view>
#include <cstdint>

/*
* Struct: StringHash
* Provides transparent hashing for unordered_maps so string_view const char * can be used as a key directly
* 
*	operator(): Returns the hash of the supplied string_view, const char *, or string
*/
struct StringHash
{
	using is_transparent = void;

	std::size_t operator()(std::string_view sv) const noexcept;
	std::size_t operator()(const std::string &s) const noexcept;
	std::size_t operator()(const char *cc) const noexcept;
};

#endif
