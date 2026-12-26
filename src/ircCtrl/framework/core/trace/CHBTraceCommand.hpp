#ifndef CHBTRACECOMMAND_HPP
#define CHBTRACECOMMAND_HPP

#include "framework/core/stream/CHBByteStream.hpp"

class CHBTraceCommand
{
private:
    UInt8 mCommand;
    UInt32 mValue;
    CHBTraceCommand* mpNext;
    CHBByteStream mData;

public:
    void readData(UInt8& data) const;
    void writeData(UInt8 const& data);
};

#endif
