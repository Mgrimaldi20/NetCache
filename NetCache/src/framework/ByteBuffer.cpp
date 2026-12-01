#include <utility>

#include "ByteBuffer.h"

ByteBuffer::ByteBuffer(std::string::size_type prealloc)
	: offset(0),
	buffer()
{
	buffer.reserve(prealloc);
}

ByteBuffer::ByteBuffer(std::string buf)
	: offset(0),
	buffer(std::move(buf))
{
}

ByteBuffer::ByteBuffer(std::string_view buf)
	: offset(0),
	buffer(buf)
{
}

char &ByteBuffer::operator[](std::size_t index) noexcept
{
	return buffer[index];
}

constexpr std::size_t ByteBuffer::Size() const noexcept
{
	return buffer.size();
}

constexpr bool ByteBuffer::Empty() const noexcept
{
	return buffer.empty();
}

std::string ByteBuffer::Build() &&
{
	return std::move(buffer);
}

std::string_view ByteBuffer::ReadString(std::size_t length)
{
	if (Size() < length)
		return {};

	return std::string_view(buffer.data(), length);
}
