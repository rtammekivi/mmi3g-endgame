#ifndef CASWDLMETAINFO_HPP
#define CASWDLMETAINFO_HPP

#include "swdl/CSwdlLock.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlVector.hpp"

class CASWDLMetaInfoKey
{
private:
    CSwdlString mName;
    UInt8 mHwIndex;
    Int32 mReserved0;
    Int32 mReserved1;
    Int32 mReserved2;
    Int32 mReserved3;
    CSwdlString mFrom;
    CSwdlString mTo;
    Int32 mReserved4[5];

public:
    CASWDLMetaInfoKey(CSwdlString const& name, UInt8 hwIndex, Int32 value0, Int32 value1);
    virtual ~CASWDLMetaInfoKey();
    CSwdlString getName() const;
};

template <class T>
class CSwdlReference
{
private:
    mutable T* mpObject;

    T* release() const;

public:
    CSwdlReference(T* pObject = 0);
    ~CSwdlReference();
    CSwdlReference<T>& operator=(CSwdlReference<T> const& rhs);
    T* operator->() const;
    T* get() const;
};

struct SMetaInfoLine
{
    CSwdlString mKey;
    CSwdlString mValue;

    SMetaInfoLine();
};

struct SMetaInfoSection
{
    CSwdlString mName;
    CSwdlString mText;
    CSwdlVector<CSwdlReference<SMetaInfoLine> > mLines;

    SMetaInfoSection();
};

typedef CSwdlVector<CSwdlReference<SMetaInfoSection> > CMetaInfoSections;

class CASWDLMetaInfoParser
{
private:
    CMetaInfoSections* mpSections;

public:
    CASWDLMetaInfoParser(UInt8 const* pData, UInt32 size);
    ~CASWDLMetaInfoParser();
    Int32 parse(CMetaInfoSections* pSections);
    void addSection(char const* pText);
    void addLine(char const* pKey, char const* pValue);
};

class CASWDLMetaInfo
{
private:
    CMetaInfoSections mSections;
    CHBMutex& mMutex;
    Int32 mReserved;
    Int32 mImageIndex;

    bool findLink(CSwdlString const& section, CSwdlString& link, CSwdlVector<CSwdlString>& links) const;
    bool getLinkedSection(CSwdlString const& section, CSwdlString& link) const;
    Int32 findSection(CSwdlString const& section) const;

public:
    CASWDLMetaInfo(CHBMutex& mutex);
    virtual ~CASWDLMetaInfo();
    Int32 parse(UInt8 const* pData, UInt32 size, Int32& line);
    void clear();
    void resetImageIndex() { mImageIndex = 0; }
    Int32 findNextImage(CSwdlString device);
    CSwdlString getImageName(Int32 section) const;
    CSwdlString getValue(Int32 section, CSwdlString const& key) const;
    CSwdlString getSection(Int32 index) const;
    CSwdlString getValue(CSwdlString const& section, CSwdlString const& key) const;
    bool getValue(CSwdlString const& device, CSwdlString const& name, UInt32 hwIndex, CSwdlString const* pMode,
        CSwdlString const& type, CSwdlString const& key, CSwdlString& value) const;
    bool hasKey(CSwdlString const& key) const;
    CSwdlString getUpdateType(CSwdlString const& device, CASWDLMetaInfoKey const& key,
        CSwdlString const* pDefault) const;
    CSwdlString getPath(CSwdlString const& device, CSwdlString const& name, CSwdlString const& hwIndex,
        CSwdlString const& mode, CSwdlString const& type, CSwdlString const& fileName) const;
};

#endif
