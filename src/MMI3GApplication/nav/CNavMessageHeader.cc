/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CNavListRequest=0x09869f78 _ZN15CNavListRequestC1ERKS_=0x081d04f0 _ZN13CNavByteListAC1ERKS_=0x081d04c8 */
#pragma interface

#include "CHBString.h"

class CNavSpeechText {
public:
    CNavSpeechText &operator=(const CNavSpeechText &other) __asm__("FUN_081da580");

private:
    unsigned short m_0;
    unsigned short m_2;
    unsigned short m_4;
    CHBString m_text;
};

CNavSpeechText &CNavSpeechText::operator=(const CNavSpeechText &other)
{
    if (&other != this) {
        m_0 = other.m_0;
        m_2 = other.m_2;
        m_4 = other.m_4;
        m_text = other.m_text;
    }
    return *this;
}

class CNavByteListA {
public:
    CNavByteListA(const CNavByteListA &other);

private:
    int m_0[5];
};

class CNavListRequest {
public:
    CNavListRequest(const CNavListRequest &other);
    virtual ~CNavListRequest();

private:
    int m_4;
    CNavByteListA m_8;
    int m_28;
};

CNavListRequest::CNavListRequest(const CNavListRequest &other) : m_4(other.m_4), m_8(other.m_8), m_28(other.m_28)
{
}
