#ifndef CHBBYTESTREAM_HPP
#define CHBBYTESTREAM_HPP

#include "framework/core/base/THBRefCountPointer.hpp"
#include "framework/core/oswrapper/CHBThreadSafeRefCounter.hpp"
#include "framework/core/stream/IHBIOStream.hpp"

class CHBByteStream : public IHBIOStream
{
private:
    class CHBData : public CHBThreadSafeRefCounter
    {
    public:
        static CHBData* create(UInt32 initialSize);
        virtual ~CHBData();
        virtual void lastReferenceRemoved();

        UInt8 mBuffer[1];

    private:
        static CHBData sNullData;
        CHBData();
        CHBData(CHBData const&);
        CHBData& operator=(CHBData const&);
    };

    THBRefCountPointer<CHBData> mpData;
    UInt32 mCapacity;
    UInt32 mWriteIdx;
    mutable UInt32 mReadIdx;

public:
    CHBByteStream();
    CHBByteStream(UInt32 const initialCapacity);
    CHBByteStream(CHBByteStream const& other);
    virtual ~CHBByteStream();
    CHBByteStream& operator=(CHBByteStream const& other);
    virtual void flush();
    virtual bool waitToWrite(HBOSTypes::WaitTimeout const timeout);
    virtual bool waitToRead(HBOSTypes::WaitTimeout const timeout);
    virtual void ready();
    void resetRead() const;
    void resetWrite();
    void reset();
    UInt32 const size() const;
    UInt32 const getAvailableBytes() const;
    UInt32 const capacity() const;
    UInt8 const* getBuffer() const;

protected:
    virtual UInt32 const doRead(void* buffer, UInt32 const bufSize) const;
    virtual UInt32 const doWrite(void const* pBuffer, UInt32 const bufSize);

private:
    void reserve(UInt32 newCapacity, bool forceClone);
};

inline void CHBByteStream::resetRead() const
{
    mReadIdx = 0;
}

inline void CHBByteStream::resetWrite()
{
    mWriteIdx = 0;
}

inline void CHBByteStream::reset()
{
    resetRead();
    resetWrite();
}

inline UInt32 const CHBByteStream::size() const
{
    return mWriteIdx;
}

inline UInt32 const CHBByteStream::getAvailableBytes() const
{
    return mWriteIdx - mReadIdx;
}

inline UInt32 const CHBByteStream::capacity() const
{
    return mCapacity;
}

#endif
