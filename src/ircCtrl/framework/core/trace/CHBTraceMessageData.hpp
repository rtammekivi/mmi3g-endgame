#ifndef CHBTRACEMESSAGEDATA_HPP
#define CHBTRACEMESSAGEDATA_HPP

#include "framework/core/stream/CHBByteStream.hpp"
#include "framework/core/trace/HBTraceTypes.hpp"

class CHBTraceMessageData
{
public:
    class CHBBodyStream : public CHBByteStream
    {
    public:
        CHBBodyStream();
        virtual ~CHBBodyStream();
        void writeUInt8(UInt8 const n);
        void writeUInt16(UInt16 const n);
        void writeUInt32(UInt32 const n);
        void writeString(char const* p, UInt32 const maxLen, UInt32 const minLen);

    private:
        CHBBodyStream(CHBBodyStream const&);
    };

    typedef UInt16 TraceDataLen;

private:
    UInt8 mMessageHeader[4];
    CHBBodyStream mMessageBody;
    CHBTraceMessageData* mpNext;

public:
    CHBTraceMessageData(HBTraceTypes::Type const type, HBTraceTypes::SubType const subType,
        TraceDataLen const traceDataLen);
    ~CHBTraceMessageData();
    void setType(HBTraceTypes::Type const type);
    void setSubType(HBTraceTypes::SubType const subType);
    void setTraceDataLen(TraceDataLen const traceDataLen);
    CHBBodyStream const& getBody() const;
    CHBBodyStream& getBodyToWrite();

private:
    CHBTraceMessageData(CHBTraceMessageData const&);
    CHBTraceMessageData& operator=(CHBTraceMessageData const&);
};

inline void CHBTraceMessageData::setType(HBTraceTypes::Type const type)
{
    mMessageHeader[0] = type;
}

inline void CHBTraceMessageData::setSubType(HBTraceTypes::SubType const subType)
{
    mMessageHeader[1] = subType;
}

inline void CHBTraceMessageData::setTraceDataLen(TraceDataLen const traceDataLen)
{
    mMessageHeader[2] = traceDataLen;
    mMessageHeader[3] = traceDataLen >> 8;
}

inline CHBTraceMessageData::CHBBodyStream const& CHBTraceMessageData::getBody() const
{
    return mMessageBody;
}

inline CHBTraceMessageData::CHBBodyStream& CHBTraceMessageData::getBodyToWrite()
{
    return mMessageBody;
}

#endif
