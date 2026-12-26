#include "swdl/CSwdlString.hpp"

CSwdlString::CSwdlString()
    : mDecimal(true), mWidth(0)
{
}

CSwdlString::~CSwdlString()
{
}

CSwdlString::CSwdlString(char const* pString)
    : mString(pString), mDecimal(true), mWidth(0)
{
}

CSwdlString::CSwdlString(CHBString const& string)
    : mString(string), mDecimal(true), mWidth(0)
{
}

char const* CSwdlString::getBuffer() const
{
    return mString.getBuffer();
}

CSwdlString& CSwdlString::operator=(CSwdlString const& rhs)
{
    mString = rhs.mString;
    return *this;
}

CSwdlString& CSwdlString::operator<<(CSwdlString const& rhs)
{
    *this = CSwdlString(mString + rhs.mString);
    return *this;
}
