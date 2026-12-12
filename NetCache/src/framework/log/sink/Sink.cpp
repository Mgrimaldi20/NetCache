#include "Sink.h"

Sink::Sink(std::vector<std::shared_ptr<Policy>> policies)
	: policies(std::move(policies))
{
}

void Sink::Emit(Entry &entry)
{
	for (auto &policy : policies)
	{
		if (!policy->Transform(entry))
			return;
	}

	Write(entry);
}
