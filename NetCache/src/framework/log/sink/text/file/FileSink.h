#ifndef NETCACHE_FRAMEWORK_LOG_SINK_TEXT_FILE_FILESINK_H
#define NETCACHE_FRAMEWORK_LOG_SINK_TEXT_FILE_FILESINK_H

#include <filesystem>
#include <fstream>

#include "framework/log/sink/text/TextSink.h"

/*
* Class: FileSink
* An implementation of the Sink interface to write a log entry to the file specified by the path.
* The Sink will create the file and directory/s if they do not exist.
* 
*	Write: Writes a formatted log entry to the file opened
*	Flush: Immediately writes to the file instead of buffering
*	GetName: Gets the name of the file Sink, will be the name of the file
*	SetFormatter: Sets the internal formatter to a newly defined one
*/
class FileSink : public TextSink
{
public:
	FileSink(
		const std::filesystem::path &fullpath,
		std::unique_ptr<TextFormatter> formatter = {},
		std::vector<std::shared_ptr<Policy>> policies = {}
	);

	virtual ~FileSink() = default;

	void Flush() override final;
	std::string_view GetName() const override final;

	void SetFormatter(std::unique_ptr<TextFormatter> fmtter) override final;

protected:
	void Write(const Entry &entry) override final;

private:
	std::ofstream logfile;

	std::string sinkname;
	std::unique_ptr<TextFormatter> formatter;
};

#endif
