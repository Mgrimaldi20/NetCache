#ifndef NETCACHE_FRAMEWORK_BYTEBUFFER_H
#define NETCACHE_FRAMEWORK_BYTEBUFFER_H

#include <string>
#include <string_view>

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
	return T();
}

template<Concepts::ValidUIntUnderlyingType T>
inline T ByteBuffer::PeekUInt()
{
	return T();
}

template<Concepts::ValidUIntType T>
inline T ByteBuffer::ReadUInt()
{
	return T();
}

template<Concepts::ValidUIntUnderlyingType T>
inline T ByteBuffer::ReadUInt()
{
	return T();
}

template<Concepts::ValidUIntType T>
inline ByteBuffer &ByteBuffer::WriteUInt(const T val)
{
	// TODO: insert return statement here
}

template<Concepts::ValidUIntUnderlyingType T>
inline ByteBuffer &ByteBuffer::WriteUInt(const T val)
{
	// TODO: insert return statement here
}

#endif
