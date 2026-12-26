#include "framework/core/stream/HBStreamable.hpp"
#include "framework/core/trace/CHBTraceCommand.hpp"

void CHBTraceCommand::readData(UInt8& data) const
{
    mData >> data;
}

void CHBTraceCommand::writeData(UInt8 const& data)
{
    mData << data;
}
