#include <chrono>
#include <iterator>

#include "Log.h"

Log::Log(std::string logname, std::shared_ptr<Driver> driver)
	: logname(std::move(logname)),
	driver(std::move(driver))
{
	Info("Attached new driver: {}", this->driver->GetName());

	for (const auto &sink : this->driver->GetSinkConfig())
	{
		Info("Attached sink: {}", sink.GetName());

		for (const auto &policy : sink.GetPolicyConfig())
			Info("\t- Attached policy: {}", policy);
	}

	Info("Logger started: {}", this->logname);
}

Log::~Log()
{
	Info("Shutting down the Logger: {}", logname);
}

EntryBuilder Log::Debug(std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, loc)
		.Name(logname)
		.Level(Entry::Level::Debug)
		.Message(std::move(msg));
}

EntryBuilder Log::Info(std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, loc)
		.Name(logname)
		.Level(Entry::Level::Info)
		.Message(std::move(msg));
}

EntryBuilder Log::Warn(std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, loc)
		.Name(logname)
		.Level(Entry::Level::Warn)
		.Message(std::move(msg));
}

EntryBuilder Log::Error(std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, loc)
		.Name(logname)
		.Level(Entry::Level::Error)
		.Message(std::move(msg));
}

EntryBuilder Log::Fatal(std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, loc)
		.Name(logname)
		.Level(Entry::Level::Fatal)
		.Message(std::move(msg));
}
