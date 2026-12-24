#ifndef NETCACHE_FRAMEWORK_LOG_FORMATTER_CONFIG_FORMATTERCONFIG_H
#define NETCACHE_FRAMEWORK_LOG_FORMATTER_CONFIG_FORMATTERCONFIG_H

#include <filesystem>

/*
* Struct: FormatterConfig
* Configuration class for the formatters, provides all a formatter needs to operate and format a message
*/
struct FormatterConfig
{
	std::filesystem::path srcroot;
};

#endif
