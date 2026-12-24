#include <chrono>
#include <format>
#include <iterator>
#include <source_location>
#include <stacktrace>
#include <string_view>
#include <cstdint>
#include <filesystem>

#include "BasicTextFormatter.h"

BasicTextFormatter::BasicTextFormatter(const FormatterConfig &fmtcfg)
	: root(fmtcfg.srcroot)
{
}

std::string BasicTextFormatter::Format(const Entry &entry) const
{
	std::chrono::zoned_time localtime(
		std::chrono::current_zone(),
		std::chrono::floor<std::chrono::seconds>(entry.timestamp)
	);

	return std::format(
		"{:%F %H:%M:%S %Z} [{}] [{}] {}{}{}\n",
		localtime,
		entry.logname,
		entry.GetLevelStr(entry.level),
		entry.message,
		GetSourceLocation(entry),
		GetStacktrace(entry)
	);
}

constexpr std::string BasicTextFormatter::NormalizeFileName(std::filesystem::path path) const
{
	if (path.empty())
		return {};

	if (root.empty())
		return path.filename().string();

	auto rel = path.lexically_normal().lexically_relative(root.lexically_normal());

	if (!rel.empty() && *rel.begin() != ".." && !rel.is_absolute())
		return rel.generic_string();

	return path.filename().string();
}

std::string BasicTextFormatter::GetSourceLocation(const Entry &entry) const
{
	if (!entry.location.has_value())
		return {};

	std::source_location srcloc = entry.location.value();

	return std::format(
		"\n\t>> {}\n\t>> {}({},{})",
		srcloc.function_name(),
		NormalizeFileName(srcloc.file_name()),
		srcloc.line(),
		srcloc.column()
	);
}

std::string BasicTextFormatter::GetStacktrace(const Entry &entry) const
{
	if (!entry.stacktrace.has_value() || entry.stacktrace.value().empty())
		return {};

	auto &traces = *entry.stacktrace;

	constexpr std::string_view separator = "\n------------------------------------------------------------";

	std::string out;

	constexpr std::size_t CHARS_PER_STACKTRACE = 160;
	out.reserve(separator.size() + (traces.size() * CHARS_PER_STACKTRACE));
	out.append(separator);

	auto inserter = std::back_inserter(out);

	for (const auto &trace : traces)
	{
		std::format_to(
			inserter,
			"\n\t>> {}({})\n\t>> {}{}",
			NormalizeFileName(std::move(trace.source_file())),
			trace.source_line(),
			trace.description(),
			separator
		);
	}

	return out;
}
