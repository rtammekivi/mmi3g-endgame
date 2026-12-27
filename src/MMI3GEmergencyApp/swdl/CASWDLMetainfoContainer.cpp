#include <stdio.h>
#include <string.h>

#include "swdl/CASWDLMetaInfo.hpp"
#include "swdl/CSwdlLock.hpp"
#include "swdl/SwdlAssert.hpp"

extern Int32 metaInfoLine;

template <class T>
CSwdlReference<T>::CSwdlReference(T* pObject)
    : mpObject(pObject)
{
}

template <class T>
CSwdlReference<T>::~CSwdlReference()
{
    delete mpObject;
}

template <class T>
T* CSwdlReference<T>::release() const
{
    T* pObject = mpObject;
    mpObject = 0;
    return pObject;
}

template <class T>
CSwdlReference<T>& CSwdlReference<T>::operator=(CSwdlReference<T> const& rhs)
{
    if (&rhs != this)
    {
        delete mpObject;
        mpObject = rhs.release();
    }
    return *this;
}

template <class T>
T* CSwdlReference<T>::operator->() const
{
    if (mpObject == 0)
    {
#line 105
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    return mpObject;
}

template <class T>
T* CSwdlReference<T>::get() const
{
    return mpObject;
}

CSwdlString CASWDLMetaInfoKey::getName() const
{
    return mName;
}

CASWDLMetaInfoKey::~CASWDLMetaInfoKey()
{
}

CASWDLMetaInfo::~CASWDLMetaInfo()
{
}

CASWDLMetaInfo::CASWDLMetaInfo(CHBMutex& mutex)
    : mSections(4, 25),
      mMutex(mutex),
      mReserved(0),
      mImageIndex(0)
{
}

void CASWDLMetaInfo::clear()
{
    CSwdlLock lock(mMutex);
    mSections.clear();
    mSections.shrink();
}

Int32 CASWDLMetaInfo::parse(UInt8 const* pData, UInt32 size, Int32& line)
{
    CSwdlLock lock(mMutex);
    clear();
    CASWDLMetaInfoParser parser(pData, size);
    Int32 result = parser.parse(&mSections);
    line = metaInfoLine;
    return result;
}

bool CASWDLMetaInfo::getLinkedSection(CSwdlString const& section, CSwdlString& link) const
{
    CSwdlLock lock(mMutex);
    CSwdlVector<CSwdlString> links(1, 1);
    return findLink(section, link, links);
}

Int32 CASWDLMetaInfo::findNextImage(CSwdlString device)
{
    CSwdlLock lock(mMutex);
    CSwdlString type("ImageLayout");
    Int32 count = mSections.getSize();
    if (mImageIndex >= count)
    {
        return -1;
    }
    for (Int32 i = mImageIndex; i < count; ++i)
    {
        ++mImageIndex;
        CSwdlReference<SMetaInfoSection>& section = mSections[i];
        char deviceName[50];
        char sectionType[50];
        char name[50];
        char end[100];
        if (sscanf(section->mName.getBuffer(), "[%[^\\]\\%[^\\]\\%[^]]%s", deviceName, sectionType, name, end) == 4
            && strlen(end) == 1 && end[0] == ']')
        {
            if ((device.isEmpty() || device.compare(CSwdlString(deviceName), true) == 0)
                && (type.isEmpty() || type.compare(CSwdlString(sectionType), true) == 0))
            {
                CSwdlString link;
                if (getLinkedSection(section->mName, link))
                {
                    return findSection(link);
                }
                return i;
            }
        }
    }
    return -1;
}

SMetaInfoLine::SMetaInfoLine()
{
}

SMetaInfoSection::SMetaInfoSection()
    : mLines(4, 1)
{
}

void CASWDLMetaInfoParser::addLine(char const* pKey, char const* pValue)
{
    if (mpSections != 0)
    {
        CSwdlReference<SMetaInfoSection>& section = (*mpSections)[mpSections->getSize() - 1];
        CSwdlReference<SMetaInfoLine> line(new SMetaInfoLine);
        line->mKey = pKey;
        line->mKey = line->mKey.toLower();
        line->mValue = pValue;
        section->mLines.append(line);
    }
}

void addMetaInfoLine(CASWDLMetaInfoParser* pParser, char const* pKey, char const* pValue)
{
    if (pParser != 0)
    {
        pParser->addLine(pKey, pValue);
    }
}

void CASWDLMetaInfoParser::addSection(char const* pText)
{
    CSwdlReference<SMetaInfoSection> section(new SMetaInfoSection);
    if (section.get() != 0)
    {
        section->mText = pText;
        section->mName = section->mText.toLower();
        if (mpSections != 0)
        {
            mpSections->append(section);
        }
    }
}

void addMetaInfoSection(CASWDLMetaInfoParser* pParser, char const* pText)
{
    if (pParser != 0)
    {
        pParser->addSection(pText);
    }
}

template Int32 CSwdlVector<CSwdlReference<SMetaInfoLine> >::getSize() const;
template CSwdlReference<SMetaInfoLine> const& CSwdlVector<CSwdlReference<SMetaInfoLine> >::operator[](Int32) const;
template CSwdlReference<SMetaInfoSection> const& CSwdlVector<CSwdlReference<SMetaInfoSection> >::operator[](Int32)
    const;
template Int32 CSwdlVector<UInt32>::getSize() const;
template UInt32& CSwdlVector<UInt32>::operator[](Int32);
template Int32 CSwdlVector<UInt8>::getSize() const;
template UInt8 const& CSwdlVector<UInt8>::operator[](Int32) const;
template void CSwdlVector<UInt8>::clear();
