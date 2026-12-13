#ifndef NETCACHE_FRAMEWORK_STRINGHASH_H
#define NETCACHE_FRAMEWORK_STRINGHASH_H

#include <string>
#include <string_view>
#include <cstdint>

/*
* Struct: StringHash
* Provides transparent hashing for unordered_maps so string_view const char * can be used as a key directly.
* Combinedhash to add additional hashing on top of StringHash as a base, allows for more complex type hashing.
* 
*	operator(): Returns the hash of the supplied string_view, string, or const char *
*/
struct StringHash
{
	using is_transparent = void;

	template<typename ...Ts>
	struct CombinedHash : Ts...
	{
		using is_transparent = void;
		using Ts::operator()...;
	};

	std::size_t operator()(std::string_view sv) const noexcept;
	std::size_t operator()(const std::string &s) const noexcept;
	std::size_t operator()(const char *cc) const noexcept;
};

#endif
