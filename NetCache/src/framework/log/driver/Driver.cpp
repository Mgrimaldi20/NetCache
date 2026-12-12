#include "Driver.h"

Driver::Driver(std::string drivername, std::vector<std::shared_ptr<Sink>> sinks)
	: drivername(std::move(drivername)),
	sinks(std::move(sinks))
{
}

void Driver::Submit(Entry &entry)
{
	for (auto &sink : sinks)
		sink->Emit(entry);
}

std::string_view Driver::GetName() const
{
	return drivername;
}
