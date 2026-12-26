#ifndef HBSTREAMABLE_HPP
#define HBSTREAMABLE_HPP

#include "framework/core/stream/IHBIStream.hpp"
#include "framework/core/stream/IHBOStream.hpp"

__attribute__((noinline)) inline IHBIStream const& operator>>(IHBIStream const& stream, UInt8& input)
{
    stream.read(&input, sizeof(input));
    return stream;
}

__attribute__((noinline)) inline IHBOStream& operator<<(IHBOStream& stream, UInt8 const& output)
{
    stream.write(&output, sizeof(output));
    return stream;
}

#endif
