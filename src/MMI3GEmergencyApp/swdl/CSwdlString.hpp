#ifndef CSWDLSTRING_HPP
#define CSWDLSTRING_HPP

#include "framework/core/tscontainers/CHBString.hpp"

class CSwdlString
{
private:
    CHBString mString;
    bool mDecimal;
    Int32 mWidth;

public:
    CSwdlString();
    CSwdlString(char const* pString);
    CSwdlString(CHBString const& string);
    CSwdlString(CSwdlString const& string);
    ~CSwdlString();
    CSwdlString& operator=(CSwdlString const& rhs);
    CSwdlString& operator+=(CSwdlString const& rhs);
    CSwdlString& operator<<(CSwdlString const& rhs);
    CSwdlString& operator<<(Int32 value);
    CSwdlString& operator<<(UInt32 value);
    CSwdlString operator+(CSwdlString const& rhs) const;
    bool operator==(char const* pString) const;
    bool operator==(CSwdlString const& rhs) const;
    bool operator!=(char const* pString) const;
    bool operator!=(CSwdlString const& rhs) const;
    CSwdlString substr(Int32 from, Int32 to) const;
    CSwdlString substr(Int32 from) const;
    CSwdlString trimmed() const;
    CSwdlString toLower() const;
    CSwdlString toUpper() const;
    CSwdlString replace(char from, char to) const;
    CSwdlString replace(CSwdlString const& from, CSwdlString const& to) const;
    CSwdlString& setDecimal(bool decimal);
    CSwdlString& setWidth(Int32 width);
    Int32 charAt(Int32 position) const;
    Int32 indexOf(CSwdlString const& string, Int32 from = 0) const;
    Int32 lastIndexOf(CSwdlString const& string) const;
    bool startsWith(CSwdlString const& string, Int32 from = 0) const;
    bool endsWith(CSwdlString const& string) const;
    Int32 compare(CSwdlString const& string, bool ignoreCase) const;
    Int32 length() const;
    bool isEmpty() const;
    char const* getBuffer() const;
    CHBString const& getString() const;
};

#endif
