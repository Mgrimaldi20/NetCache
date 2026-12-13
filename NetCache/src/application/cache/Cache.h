#ifndef NETCACHE_APPLICATION_CACHE_CACHE_H
#define NETCACHE_APPLICATION_CACHE_CACHE_H

#include <vector>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <cstdint>

#include "store/KVStore.h"

#include "framework/log/Log.h"

class Cache
{
public:
	Cache(std::shared_ptr<Log> log, unsigned int numthreads, std::size_t numshards = 0);
	~Cache();

	std::optional<std::string> Get(const CacheTypes::HashedKey &key);
	KVStore::SetResult Set(const CacheTypes::HashedKey &key, std::string_view value);
	bool Del(const CacheTypes::HashedKey &key);

private:
	static std::size_t ResolveShardCount(unsigned int numthreads, std::size_t numshards);

	std::vector<KVStore> shards;
	std::size_t shardmask;

	std::shared_ptr<Log> log;
};

#endif
