#include "KVStore.h"

std::optional<std::string> KVStore::Get(const CacheTypes::HashedKey &key)
{
	std::shared_lock lock(mtx);

	auto it = kvstore.find(key);

	if (it == kvstore.end())
		return std::nullopt;

	return it->second.value;
}

KVStore::SetResult KVStore::Set(const CacheTypes::HashedKey &key, std::string_view value)
{
	std::unique_lock lock(mtx);

	try
	{
		if (auto it = kvstore.find(key); it != kvstore.end())
		{
			it->second.value = value;
			return SetResult::Updated;
		}

		kvstore.emplace(std::string(key), KVStore::Entry{ .value = std::string(value) });
		return SetResult::Inserted;
	}

	catch (...)
	{
		return KVStore::SetResult::Error;
	}
}

bool KVStore::Del(const CacheTypes::HashedKey &key)
{
	std::unique_lock lock(mtx);

	return kvstore.erase(key) > 0;
}
