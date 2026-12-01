#include <utility>

#include "StringHash.h"

std::size_t StringHash::operator()(std::string_view sv) const noexcept
{
	return std::hash<std::string_view>{}(sv);
}

std::size_t StringHash::operator()(const std::string &s) const noexcept
{
	return std::hash<std::string_view>{}(s);
}

std::size_t StringHash::operator()(const char *cc) const noexcept
{
	return std::hash<std::string_view>{}(cc);
}
