#ifndef CHBSTRING_HPP
#define CHBSTRING_HPP

#include <stdarg.h>
#include <string.h>
#include "framework/core/base/HBTypes.h"

class IHBIStream;
class IHBOStream;

class CHBString
{
public:
    class const_iterator
    {
        friend class CHBString;

    private:
        char* mChar;
        static char sInvalidChar;
    public:
        const_iterator();
        const_iterator(const_iterator const&);
        ~const_iterator();
        const_iterator& operator++();
        const_iterator operator++(int);
        const_iterator& operator+=(Int32);
        const_iterator operator+(Int32);
        const_iterator& operator--();
        const_iterator operator--(int);
        const_iterator& operator-=(Int32);
        const_iterator operator-(Int32);
        bool operator==(const_iterator const&) const;
        bool operator!=(const_iterator const&) const;
        const_iterator& operator=(const_iterator const&);
        WChar operator*() const;
    private:
        const_iterator(char const*);
        void incrementSteps(char**, Int32) const;
    };
    struct StringData
    {
        UInt32 refCnt;
        UInt32 capacity;
        UInt32 size;
        UInt32 length;
        char charBegin;
        char charArray[1];
    };
    static CHBString const null;
private:
    static StringData nullData;
    StringData* mStrObj;
public:
    CHBString();
    CHBString(UInt32);
    CHBString(CHBString const&);
    CHBString(char const*);
    CHBString(char const*, UInt32);
    CHBString(WChar const*);
    CHBString(WChar const*, WChar const*);
    ~CHBString();
    bool isASCII() const;
    bool isEmpty() const;
    bool isNull() const;
    UInt32 getLength() const;
    UInt32 getBufferLength() const;
    CHBString& append(CHBString const&);
    CHBString& append(char const*);
    CHBString& replaceArg(CHBString const&);
    const_iterator find(CHBString const&) const;
    const_iterator find(CHBString const&, const_iterator const&) const;
    const_iterator findRev(CHBString const&) const;
    const_iterator findRev(CHBString const&, const_iterator const&) const;
    CHBString& insert(const_iterator&, CHBString const&);
    CHBString& remove(const_iterator&, UInt32);
    CHBString& replace(const_iterator&, UInt32, CHBString const&);
    CHBString getLeft(UInt32) const;
    CHBString getLeft(const_iterator const&) const;
    CHBString getRight(UInt32) const;
    CHBString getRight(const_iterator const&) const;
    CHBString getMid(const_iterator const&, UInt32) const;
    CHBString& trim();
    void truncate(UInt32);
    void truncate(const_iterator const&);
    UInt32 getCapacity() const;
    void reserve(UInt32);
    void squeeze();
    void detach();
    CHBString operator+(CHBString const&) const;
    CHBString& operator=(CHBString const&);
    CHBString& operator=(char const*);
    CHBString& operator+=(CHBString const&);
    CHBString& operator+=(char const*);
    bool operator!=(CHBString const&) const;
    bool operator==(CHBString const&) const;
    WChar operator[](UInt32) const;
    bool format(char const*, ...);
    bool strprintf(char*, UInt32, char const*, ...);
    void swap(CHBString&);
    const_iterator getStart() const;
    const_iterator getEnd() const;
    char const* getBuffer() const;
    CHBString& replaceAll(CHBString const&, CHBString const&);
    static IHBOStream& toDSIStream(IHBOStream&, CHBString const&);
    static IHBIStream const& fromDSIStream(IHBIStream const&, CHBString&);
private:
    CHBString& append(char const*, UInt32);
    const_iterator findString(const_iterator, CHBString const&, bool) const;
    void addReference(bool, UInt32);
    void removeReference();
    void fromWCharSequence(WChar const*, WChar const*);
    void fromUCS2Sequence(UInt16 const*, UInt32);
    void fromUCS4Sequence(UInt32 const*, UInt32);
    void charConstruct(char const*, size_t);
    bool doFormat(char*, UInt32, char const*, va_list);
};

inline CHBString::const_iterator::const_iterator(char const* pChar)
    : mChar(const_cast<char*>(pChar))
{
}

inline CHBString::const_iterator::const_iterator(const_iterator const& iter)
    : mChar(iter.mChar)
{
}

inline CHBString::const_iterator::~const_iterator()
{
    mChar = &sInvalidChar;
}

inline bool CHBString::const_iterator::operator==(const_iterator const& rhs) const
{
    return mChar == rhs.mChar;
}

inline bool CHBString::const_iterator::operator!=(const_iterator const& rhs) const
{
    return mChar != rhs.mChar;
}

inline CHBString::const_iterator& CHBString::const_iterator::operator+=(Int32 steps)
{
    incrementSteps(&mChar, steps);
    return *this;
}

inline CHBString::CHBString()
    : mStrObj(&nullData)
{
}

inline bool CHBString::isEmpty() const
{
    return mStrObj->length == 0;
}

inline bool CHBString::isASCII() const
{
    return mStrObj->size <= mStrObj->length;
}

inline UInt32 CHBString::getLength() const
{
    return mStrObj->length;
}

inline CHBString& CHBString::operator=(CHBString const& rhs)
{
    if (mStrObj != rhs.mStrObj)
    {
        removeReference();
        mStrObj = rhs.mStrObj;
        addReference(false, rhs.mStrObj->capacity);
    }
    return *this;
}

inline CHBString& CHBString::operator=(char const* pString)
{
    *this = CHBString(pString);
    return *this;
}

inline bool CHBString::operator==(CHBString const& rhs) const
{
    bool result = false;
    if (mStrObj->length == rhs.mStrObj->length)
    {
        if (mStrObj == rhs.mStrObj)
        {
            result = true;
        }
        else
        {
            result = strcmp(mStrObj->charArray, rhs.mStrObj->charArray) == 0;
        }
    }
    return result;
}

inline CHBString::const_iterator CHBString::getStart() const
{
    const_iterator returnIterator(mStrObj->charArray);
    return returnIterator;
}

inline char const* CHBString::getBuffer() const
{
    return mStrObj->charArray;
}

inline UInt32 CHBString::getBufferLength() const
{
    return mStrObj->size;
}

#endif
