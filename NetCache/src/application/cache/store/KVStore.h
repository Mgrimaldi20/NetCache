#ifndef NETCACHE_APPLICATION_CACHE_STORE_KVSTORE_H
#define NETCACHE_APPLICATION_CACHE_STORE_KVSTORE_H

#include <memory>
#include <unordered_map>
#include <string>
#include <shared_mutex>
#include <string_view>
#include <optional>
#include <utility>
#include <cstdint>
#include <functional>

#include "framework/StringHash.h"

namespace CacheTypes
{
	struct HashedKey
	{
		HashedKey(std::string_view key)
			: key(key),
			hash(StringHash{}(key))
		{
		}

		bool operator==(std::string_view other) const noexcept
		{
			return key == other;
		}

		constexpr operator std::string_view() const
		{
			return key;
		}

		std::string_view key;
		std::size_t hash;
	};

	struct PrecomputedHash
	{
		using is_transparent = void;

		std::size_t operator()(const HashedKey &hk) const noexcept
		{
			return hk.hash;
		}
	};
}

/*
* Class: KVStore
* A shard object of the primary Cache to prevent lock contention, contention only happens within a shard.
* Backed by a map of entry objects, real information needs to be extracted from the Entry.
* Aligned to hardware_destructive_interface_size to sit on their own cache line.
*
*	Get: Retireves a value from the cache for a given key
*	Set: Sets a value for a given key
*	Del: Deletes a KV pair for a given key
*/
class KVStore
{
public:
	enum class SetResult
	{
		Inserted,
		Updated,
		Error
	};

	struct Entry
	{
		std::string value;
	};

	KVStore() = default;
	~KVStore() = default;

	std::optional<std::string> Get(const CacheTypes::HashedKey &key);
	KVStore::SetResult Set(const CacheTypes::HashedKey &key, std::string_view value);
	bool Del(const CacheTypes::HashedKey &key);

private:
	std::unordered_map<
		std::string,
		KVStore::Entry,
		StringHash::CombinedHash<StringHash, CacheTypes::PrecomputedHash>,
		std::equal_to<>
	> kvstore;

	mutable std::shared_mutex mtx;
};

#endif
