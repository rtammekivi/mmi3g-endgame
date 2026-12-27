#include <stdio.h>
#include <string.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/base/THBFormatString.hpp"
#include "framework/core/oswrapper/HBAtomic.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

TRACE_SCOPE_DEF(framework_core_tscontainers_CHBString_CHBString);
TRACE_SCOPE_DEF(framework_core_tscontainers_CHBString_format);

CHBString::StringData CHBString::nullData = {2, 0, 0, 0, 0, {0}};
CHBString const CHBString::null;

extern UInt8 UTF8LookUpTable[256];

UInt8 UTF8LookUpTable[256] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 255, 255};

#define HB_CAPACITY_CHECK(function, capacity) \
    if (capacity > capacity + sizeof(StringData)) \
    { \
        doAssert(__LINE__, HB_SOURCE_FILE, \
                 THBFormatString<256>("CHBString::" function ": Capacity %d not valid!", capacity)); \
    }

WChar CHBString::const_iterator::operator*() const
{
    WChar temp;
    char const* str = mChar;
    UInt8 numberOfBytes = UTF8LookUpTable[static_cast<UInt8>(*str)];
    temp = *str;
    if (numberOfBytes > 1)
    {
        char const firstChar = *str & (0xff >> (numberOfBytes + 1));
        temp = firstChar;
        --numberOfBytes;
        temp <<= numberOfBytes * 6;
        --numberOfBytes;
        do
        {
            ++str;
            temp |= (*str & 0x3f) << (numberOfBytes * 6);
        } while (numberOfBytes-- != 0);
    }
    return temp;
}

void CHBString::const_iterator::incrementSteps(char** str, Int32 steps) const
{
    if ((str != 0) & (steps != 0))
    {
        int stepsToGo = steps;
        int number = 1;
        if (steps < 0)
        {
            stepsToGo = -steps;
            number = -1;
            if (**str == 0)
            {
                --*str;
                --stepsToGo;
                while ((**str & '\xc0') == '\x80')
                {
                    --*str;
                }
            }
        }
        for (int i = 0; i < stepsToGo; ++i)
        {
            if (**str != 0)
            {
                do
                {
                    *str += number;
                } while ((**str & '\xc0') == '\x80');
            }
            else
            {
                if (steps < 0)
                {
                    ++*str;
                }
                i = stepsToGo;
            }
        }
    }
}

CHBString::CHBString(CHBString const& str)
    : mStrObj(str.mStrObj)
{
    addReference(false, str.mStrObj->capacity);
}

CHBString::CHBString(char const* str)
    : mStrObj(&nullData)
{
    TRACE_SCOPE(framework_core_tscontainers_CHBString_CHBString);
    if (str != 0)
    {
        size_t const numberOfChar = strlen(str);
        charConstruct(str, numberOfChar);
    }
}

CHBString::~CHBString()
{
    removeReference();
}

static inline bool isWhiteSpace(char const& c)
{
    return (c >= 9 && c <= 13) || c == ' ';
}

CHBString& CHBString::trim()
{
    UInt32 leading = 0;
    char const* str = mStrObj->charArray;
    while (*str && isWhiteSpace(*str))
    {
        ++str;
        ++leading;
    }
    bool trailing = false;
    UInt32 count = leading;
    if (leading < mStrObj->length)
    {
        str = mStrObj->charArray + mStrObj->size - 1;
        while (isWhiteSpace(*str))
        {
            trailing = true;
            --str;
            ++count;
        }
    }
    if (count != 0)
    {
        UInt32 const capacity = mStrObj->capacity;
#line 789
        HB_CAPACITY_CHECK("trim", capacity)
        StringData* const oldStrObj = static_cast<StringData*>(operator new(mStrObj->capacity + sizeof(StringData)));
        memcpy(oldStrObj, mStrObj, mStrObj->capacity + sizeof(StringData));
        addReference(true, mStrObj->capacity - count);
        memmove(mStrObj->charArray, oldStrObj->charArray + leading, oldStrObj->size - count + 1);
        mStrObj->length -= count;
        mStrObj->size -= count;
        if (trailing)
        {
            *(mStrObj->charArray + mStrObj->size) = 0;
        }
        operator delete(oldStrObj);
    }
    return *this;
}

WChar CHBString::operator[](UInt32 idx) const
{
    const_iterator iterator = getStart();
    iterator += idx;
    return *iterator;
}

bool CHBString::doFormat(char* pBuffer, UInt32 len, char const* pFmt, va_list args)
{
    TRACE_SCOPE(framework_core_tscontainers_CHBString_format);
    bool overflowOccured = false;
    Int32 number = vsnprintf(pBuffer, len, pFmt, args);
    if (static_cast<UInt32>(number) > len - 1)
    {
        number = len - 1;
        overflowOccured = true;
    }
    pBuffer[len - 1] = 0;
    UInt32 bytes = 0;
    Int32 loop = 0;
    char const* strChar = pBuffer;
    while (loop < number)
    {
        UInt8 steps = UTF8LookUpTable[static_cast<UInt8>(*strChar++)];
        UInt32 const usedCapacity = loop + steps;
        if ((usedCapacity > static_cast<UInt32>(number)) || steps == 0xff)
        {
            localTraceServerScope.sendFormattedError("The character sequence contains a wrong coded UTF-8 sequence !");
            break;
        }
        if (steps > 1)
        {
            UInt8 count = steps - 1;
            while (count-- != 0)
            {
                char c = *strChar;
                if (!((c & 0x80) && !(c & 0x40)))
                {
                    break;
                }
                ++strChar;
            }
            if (++count != 0)
            {
                localTraceServerScope.sendFormattedError("The character sequence contains a wrong coded UTF-8 sequence !");
                break;
            }
        }
        loop = usedCapacity;
        ++bytes;
    }
    addReference(true, loop);
    memmove(mStrObj->charArray, pBuffer, loop + 1);
    mStrObj->length = bytes;
    mStrObj->size = loop;
    *(mStrObj->charArray + mStrObj->size) = 0;
    return !overflowOccured;
}

bool CHBString::format(char const* fmt, ...)
{
    va_list argptr;
    char tmp[257];
    va_start(argptr, fmt);
    bool result = doFormat(tmp, sizeof(tmp), fmt, argptr);
    va_end(argptr);
    return result;
}

void CHBString::addReference(bool const addNew, UInt32 const capacity)
{
    if (addNew || !(mStrObj->capacity >= capacity))
    {
        if (mStrObj->refCnt > 1 || mStrObj->capacity < capacity)
        {
#line 1179
            HB_CAPACITY_CHECK("addReference", capacity)
            StringData* const pStr = static_cast<StringData*>(operator new(capacity + sizeof(StringData)));
            if (capacity >= mStrObj->capacity)
            {
                memcpy(pStr, mStrObj, mStrObj->capacity + sizeof(StringData));
            }
            else if (mStrObj != &nullData)
            {
                memcpy(pStr, mStrObj, capacity + sizeof(StringData));
            }
            else
            {
                memcpy(pStr, mStrObj, sizeof(StringData));
            }
            pStr->refCnt = 1;
            pStr->capacity = capacity;
            removeReference();
            mStrObj = pStr;
        }
    }
    else
    {
        HBAtomic::increment(mStrObj->refCnt);
    }
}

void CHBString::removeReference()
{
    if (mStrObj != &nullData)
    {
#line 1226
        HB_CHEAP_ASSERT(mStrObj->refCnt != 0)
        {
            if (!HBAtomic::testDecrement(mStrObj->refCnt))
            {
                operator delete(mStrObj);
                mStrObj = &nullData;
            }
        }
    }
}

void CHBString::charConstruct(char const* str, size_t const numberOfChar)
{
    TRACE_SCOPE(framework_core_tscontainers_CHBString_CHBString);
    addReference(true, numberOfChar);
    char const* strChar = str;
    UInt32 loop = 0;
    while (loop < numberOfChar)
    {
        UInt8 steps = UTF8LookUpTable[static_cast<UInt8>(*strChar++)];
        UInt32 const usedCapacity = loop + steps;
        if ((usedCapacity > numberOfChar) || steps == 0xff)
        {
            localTraceServerScope.sendFormattedError("The character sequence contains a wrong coded UTF-8 sequence !");
            break;
        }
        if (steps > 1)
        {
            UInt8 count = steps - 1;
            while (count-- != 0)
            {
                char c = *strChar;
                if (!((c & 0x80) && !(c & 0x40)))
                {
                    break;
                }
                ++strChar;
            }
            if (++count != 0)
            {
                localTraceServerScope.sendFormattedError("The character sequence contains a wrong coded UTF-8 sequence !");
                break;
            }
        }
        loop = usedCapacity;
        ++mStrObj->length;
    }
    mStrObj->size = loop;
    if (loop != 0)
    {
        memcpy(mStrObj->charArray, str, mStrObj->size);
        *(mStrObj->charArray + mStrObj->size) = 0;
    }
}
