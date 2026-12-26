#ifndef CHBBUFFER_HPP
#define CHBBUFFER_HPP

#include "framework/core/tscontainers/CHBRCMemoryBuffer.hpp"

class CHBBuffer
{
private:
    CHBRCMemoryBuffer mBuffer;
public:
    CHBBuffer();
    CHBBuffer(UInt32);
    ~CHBBuffer();
    UInt32 const getSize() const;
    void reserve(UInt32);
    void resize(UInt32);
    UInt32 copyTo(void const*, UInt32, UInt32);
    UInt32 copyFrom(void*, UInt32, UInt32) const;
    CHBBuffer(CHBBuffer const&);
    CHBBuffer& operator=(CHBBuffer const&);
    bool operator==(CHBBuffer const&) const;
    bool operator!=(CHBBuffer const&) const;
    void const* getBuffer() const;
private:
    void resize(UInt32, bool);
    void reserve(UInt32, bool);
};

inline void const* CHBBuffer::getBuffer() const
{
    return mBuffer.getBuffer();
}

#endif
