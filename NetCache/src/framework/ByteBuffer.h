#ifndef NETCACHE_FRAMEWORK_BYTEBUFFER_H
#define NETCACHE_FRAMEWORK_BYTEBUFFER_H

#include <cstring>
#include <string>
#include <string_view>
#include <stdexcept>
#include <format>
#include <memory>
#include <bit>
#include <type_traits>
#include <typeinfo>

#include "Concepts.h"

class ByteBuffer
{
public:
	ByteBuffer(std::string::size_type prealloc = 0);
	ByteBuffer(std::string buf);
	ByteBuffer(std::string_view buf);
	~ByteBuffer() = default;

	char &operator[](std::size_t index) noexcept;

	constexpr std::size_t Size() const noexcept;
	constexpr bool Empty() const noexcept;

	std::string Build() &&;

	std::string_view PeekString(std::size_t length);
	std::string_view ReadString(std::size_t length);
	ByteBuffer &WriteString(std::string &&str);
	ByteBuffer &WriteString(std::string_view str);

	template<Concepts::ValidUIntType T>
	inline T PeekUInt();

	template<Concepts::ValidUIntUnderlyingType T>
	inline T PeekUInt();

	template<Concepts::ValidUIntType T>
	inline T ReadUInt();

	template<Concepts::ValidUIntUnderlyingType T>
	inline T ReadUInt();

	template<Concepts::ValidUIntType T>
	inline ByteBuffer &WriteUInt(const T val);

	template<Concepts::ValidUIntUnderlyingType T>
	inline ByteBuffer &WriteUInt(const T val);

private:
	std::string::size_type offset;
	std::string buffer;
};

template<Concepts::ValidUIntType T>
inline T ByteBuffer::PeekUInt()
{
	if (Size() < sizeof(T))
		throw std::runtime_error("Insufficient data for integer [{}] read", typeid(T).name());

	T value = 0;
	std::memcpy(&value, buffer.data(), sizeof(value));

	if constexpr (std::endian::native == std::endian::little)
		value = std::byteswap(value);

	return value;
}

template<Concepts::ValidUIntUnderlyingType T>
inline T ByteBuffer::PeekUInt()
{
	return static_cast<T>(PeekUInt<std::underlying_type_t<T>>(buffer));
}

template<Concepts::ValidUIntType T>
inline T ByteBuffer::ReadUInt()
{
	constexpr std::size_t LENGTH = sizeof(T);

	T val = PeekUInt<T>();
	offset += LENGTH;

	return val;
}

template<Concepts::ValidUIntUnderlyingType T>
inline T ByteBuffer::ReadUInt()
{
	return static_cast<T>(ReadUInt<std::underlying_type_t<T>>(buffer));
}

template<Concepts::ValidUIntType T>
inline ByteBuffer &ByteBuffer::WriteUInt(const T val)
{
	constexpr std::size_t VAL_SIZE = sizeof(val);

	if constexpr (VAL_SIZE > 1 && std::endian::native == std::endian::little)
		val = std::byteswap(val);

	const std::size_t oldsize = buffer.size();

	buffer.resize_and_overwrite(oldsize + VAL_SIZE, [&](char *buf, std::size_t count)
	{
		std::construct_at(reinterpret_cast<decltype(val) *>(buf + oldsize), val);
		return count;
	});
}

template<Concepts::ValidUIntUnderlyingType T>
inline ByteBuffer &ByteBuffer::WriteUInt(const T val)
{
	return WriteUInt<std::underlying_type_t<T>>(static_cast<std::underlying_type_t<T>>(val));
}

#endif
