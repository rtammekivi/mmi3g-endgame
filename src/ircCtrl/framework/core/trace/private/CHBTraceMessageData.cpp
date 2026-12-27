#include <string.h>
#include "framework/core/trace/CHBTraceMessageData.hpp"

CHBTraceMessageData::CHBTraceMessageData(HBTraceTypes::Type const type, HBTraceTypes::SubType const subType,
    TraceDataLen const traceDataLen)
    : mMessageBody(), mpNext(0)
{
    setType(type);
    setSubType(subType);
    setTraceDataLen(traceDataLen);
}

CHBTraceMessageData::~CHBTraceMessageData()
{
    mpNext = 0;
}

CHBTraceMessageData::CHBBodyStream::CHBBodyStream()
{
}

CHBTraceMessageData::CHBBodyStream::~CHBBodyStream()
{
}

void CHBTraceMessageData::CHBBodyStream::writeUInt8(UInt8 const n)
{
    write(&n, sizeof(n));
}

void CHBTraceMessageData::CHBBodyStream::writeUInt16(UInt16 const n)
{
    UInt8 b = n & 0xff;
    write(&b, sizeof(b));
    b = n >> 8;
    write(&b, sizeof(b));
}

void CHBTraceMessageData::CHBBodyStream::writeUInt32(UInt32 const n)
{
    UInt8 b = n & 0xff;
    write(&b, sizeof(b));
    b = n >> 8;
    write(&b, sizeof(b));
    b = n >> 16;
    write(&b, sizeof(b));
    b = (n >> 16) >> 8;
    write(&b, sizeof(b));
}

void CHBTraceMessageData::CHBBodyStream::writeString(char const* p, UInt32 const maxLen, UInt32 const minLen)
{
    if (p != 0)
    {
        UInt32 len = strlen(p);
        UInt8 const c = 0;
        Int32 i;
        if (maxLen != 0 && len > maxLen - 1)
        {
            len = maxLen - 1;
        }
        write(p, len);
        for (i = (minLen != 0 && minLen > len) ? minLen - len : 1; --i >= 0;)
        {
            write(&c, sizeof(c));
        }
    }
}
