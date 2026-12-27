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

CSwdlString::CSwdlString(CSwdlString const& string)
    : mString(string.mString), mDecimal(string.mDecimal), mWidth(string.mWidth)
{
}

Int32 CSwdlString::length() const
{
    return mString.getLength();
}

bool CSwdlString::isEmpty() const
{
    return mString.isEmpty();
}

CSwdlString CSwdlString::substr(Int32 from, Int32 to) const
{
    CSwdlString result;
    result.mString = mString.getRight(length() - from).getLeft(to - from);
    return result;
}

CSwdlString CSwdlString::substr(Int32 from) const
{
    return substr(from, length());
}

CSwdlString CSwdlString::operator+(CSwdlString const& rhs) const
{
    return CSwdlString(mString + rhs.mString);
}

CHBString const& CSwdlString::getString() const
{
    return mString;
}

bool CSwdlString::operator==(char const* pString) const
{
    return mString == CSwdlString(pString).getString();
}

bool CSwdlString::operator!=(char const* pString) const
{
    return mString != CSwdlString(pString).getString();
}

CSwdlString& CSwdlString::setDecimal(bool decimal)
{
    mDecimal = decimal;
    return *this;
}

CSwdlString CSwdlString::trimmed() const
{
    CSwdlString result(*this);
    result.mString.trim();
    return result;
}

bool CSwdlString::isWide() const
{
    return !mString.isASCII();
}

CSwdlString::CSwdlString(char character)
    : mString(&character, 1),
      mDecimal(true),
      mWidth(0)
{
}

Int32 CSwdlString::lastIndexOf(CSwdlString const& string) const
{
    return getPosition(mString.findRev(string.mString), mString);
}
