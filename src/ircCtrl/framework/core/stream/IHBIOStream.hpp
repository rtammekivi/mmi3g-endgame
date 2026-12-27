#ifndef IHBIOSTREAM_HPP
#define IHBIOSTREAM_HPP

#include "framework/core/stream/IHBIStream.hpp"
#include "framework/core/stream/IHBOStream.hpp"

class IHBIOStream : public IHBIStream, public IHBOStream
{
public:
    virtual ~IHBIOStream();

protected:
    IHBIOStream();
};

#endif
