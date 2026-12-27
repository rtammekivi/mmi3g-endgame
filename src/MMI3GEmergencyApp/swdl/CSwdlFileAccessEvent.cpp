#include "swdl/CSwdlFileAccessEvent.hpp"

ISwdlFileAccessData::ISwdlFileAccessData()
    : mCount(0),
      mHandle(-1),
      mType(FILE_ACCESS_NONE),
      mResult(FILE_RESULT_NONE),
      mRequestID(0)
{
}

ISwdlFileAccessData::~ISwdlFileAccessData()
{
}

CSwdlFileAccessData::CSwdlFileAccessData()
    : mErrorCode(0)
{
}

CSwdlFileAccessData::~CSwdlFileAccessData()
{
}

Int32 CSwdlFileAccessData::getCount() const
{
    return mCount;
}

Int32 CSwdlFileAccessData::getHandle() const
{
    return mHandle;
}

Int32 CSwdlFileAccessData::getType() const
{
    return mType;
}

Int32 CSwdlFileAccessData::getResult() const
{
    return mResult;
}
