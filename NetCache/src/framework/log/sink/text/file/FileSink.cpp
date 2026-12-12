#include <ostream>
#include <print>

#include "FileSink.h"

FileSink::FileSink(
	const std::filesystem::path &fullpath,
	std::unique_ptr<TextFormatter> formatter,
	std::vector<std::shared_ptr<Policy>> policies
)
	: sinkname(fullpath.filename().string()),
	formatter(std::move(formatter)),
	TextSink(std::move(policies))
{
	if (fullpath.empty())
		throw std::runtime_error("The full path provided to the Logger is empty");

	if (!fullpath.has_filename())
		throw std::runtime_error("The full path provided to the Logger has no file name");

	if (fullpath.has_parent_path())
		std::filesystem::create_directories(fullpath.parent_path());

	logfile.open(fullpath.string());

	if (!logfile.is_open())
		throw std::runtime_error("Failed to open log file");
}

void FileSink::Write(const Entry &entry)
{
	if (formatter)
		std::print(logfile, "{}", formatter->Format(entry));
}

void FileSink::Flush()
{
	logfile.flush();
}

std::string_view FileSink::GetName() const
{
	return sinkname;
}

void FileSink::SetFormatter(std::unique_ptr<TextFormatter> fmtter)
{
	formatter = std::move(fmtter);
}
