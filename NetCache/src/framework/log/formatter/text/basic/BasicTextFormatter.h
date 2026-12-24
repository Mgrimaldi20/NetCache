#ifndef NETCACHE_FRAMEWORK_LOG_FORMATTER_TEXT_BASIC_BASICTEXTFORMATTER_H
#define NETCACHE_FRAMEWORK_LOG_FORMATTER_TEXT_BASIC_BASICTEXTFORMATTER_H

#include "framework/log/formatter/config/FormatterConfig.h"
#include "framework/log/formatter/text/TextFormatter.h"

/*
* Class: BasicTextFormatter
* A basic text formatter to turn an entry into a basic line format.
* Full file information will only be printed on debug builds for debug level logging.
*
*	Format: Turns a log entry into a formatted string
*/
class BasicTextFormatter : public TextFormatter
{
public:
	BasicTextFormatter(const FormatterConfig &fmtcfg);
	virtual ~BasicTextFormatter() = default;

	std::string Format(const Entry &entry) const override final;

private:
	constexpr std::string NormalizeFileName(std::filesystem::path path) const;

	std::string GetSourceLocation(const Entry &entry) const;
	std::string GetStacktrace(const Entry &entry) const;

	std::filesystem::path root;
};

#endif
