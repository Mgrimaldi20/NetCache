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

EntryBuilder Log::MakeEntry(Entry::Level level, std::string msg, std::source_location loc)
{
	return EntryBuilder(driver, logname, level, std::move(msg), loc);
}
