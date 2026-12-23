#ifndef NETCACHE_FRAMEWORK_LOG_SINK_FILE_FILESINK_H
#define NETCACHE_FRAMEWORK_LOG_SINK_FILE_FILESINK_H

#include <filesystem>
#include <fstream>
#include <initializer_list>

#include "framework/Concepts.h"
#include "framework/log/formatter/text/TextFormatter.h"
#include "framework/log/sink/Sink.h"

/*
* Class: FileSink
* An implementation of the Sink interface to write a log entry to the file specified by the path.
* The Sink will create the file and directory/s if they do not exist.
* 
*	Flush: Immediately writes to the file instead of buffering
*	GetName: Gets the name of the file Sink, will be the name of the file
*/
class FileSink : public Sink
{
public:
	FileSink(
		const std::filesystem::path &fullpath,
		std::unique_ptr<TextFormatter> formatter = {},
		std::vector<std::shared_ptr<Policy>> policies = {}
	);

	template<typename ...Policies>
		requires Concepts::AllDerivedFrom<Policy, Policies...>
	FileSink(
		const std::filesystem::path &fullpath,
		std::unique_ptr<TextFormatter> formatter,
		std::shared_ptr<Policies> ...policies
	);

	virtual ~FileSink() = default;

	void Flush() override final;
	std::string_view GetName() const override final;

protected:
	void Write(const Entry &entry) override final;

private:
	std::ofstream logfile;

	std::string sinkname;
	std::unique_ptr<TextFormatter> formatter;
};

template<typename ...Policies>
	requires Concepts::AllDerivedFrom<Policy, Policies...>
inline FileSink::FileSink(
	const std::filesystem::path &fullpath,
	std::unique_ptr<TextFormatter> formatter,
	std::shared_ptr<Policies> ...policies
)
	: FileSink(
		fullpath,
		std::move(formatter),
		[&]
		{
			std::vector<std::shared_ptr<Policy>> res;
			res.reserve(sizeof...(Policies));

			(res.emplace_back(std::move(policies)), ...);

			return res;
		}()
	)
{
}

#endif
