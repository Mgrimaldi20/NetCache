#include <bit>
#include <algorithm>

#include "Cache.h"

Cache::Cache(std::shared_ptr<Log> log, unsigned int numthreads, std::size_t numshards)
	: shards(ResolveShardCount(numthreads, numshards)),
	shardmask(shards.size() - 1),
	log(std::move(log))
{
	const std::size_t shardcount = shards.size();

	if (numshards > 0 && numshards != shardcount)
		this->log->Warn("Configured shard count: {} rounded up to power of 2: {}", numshards, shardcount);

	this->log->Info("Cache started with: {} shards (threads: {})", shardcount, numthreads);
}

Cache::~Cache()
{
	log->Info("Shutting down the Cache");
}

std::optional<std::string> Cache::Get(const CacheTypes::HashedKey &key)
{
	return shards[key.hash & shardmask].Get(key);
}

KVStore::SetResult Cache::Set(const CacheTypes::HashedKey &key, std::string_view value)
{
	return shards[key.hash & shardmask].Set(key, value);
}

bool Cache::Del(const CacheTypes::HashedKey &key)
{
	return shards[key.hash & shardmask].Del(key);
}

std::size_t Cache::ResolveShardCount(unsigned int numthreads, std::size_t numshards)
{
	if (numshards > 0)
		return std::max<std::size_t>(2, std::bit_ceil(numshards));

	constexpr std::size_t SHARDS_PER_WORKER_THREAD = 8;
	return std::bit_ceil(std::max<std::size_t>(1, numthreads) * SHARDS_PER_WORKER_THREAD);
}
