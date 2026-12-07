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

std::string_view ByteBuffer::PeekString(std::size_t length)
{
	if ((offset + length) < Size())
		return {};

	return std::string_view(buffer).substr(offset, length);
}

std::string_view ByteBuffer::ReadString(std::size_t length)
{
	std::string_view out(PeekString(length));
	offset += out.length();
	return out;
}

ByteBuffer &ByteBuffer::WriteString(std::string &&str)
{
	if (Empty())
		buffer = std::move(str);

	else
		buffer += str;

	return *this;
}

ByteBuffer &ByteBuffer::WriteString(std::string_view str)
{
	return WriteString(std::string(str));
}
