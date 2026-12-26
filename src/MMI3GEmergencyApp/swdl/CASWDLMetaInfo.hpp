#ifndef CASWDLMETAINFO_HPP
#define CASWDLMETAINFO_HPP

#include "framework/core/oswrapper/CHBMutex.hpp"
#include "swdl/CSwdlString.hpp"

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
};

class CASWDLMetaInfo
{
private:
    Int32 mData[8];

public:
    CASWDLMetaInfo(CHBMutex& mutex);
    virtual ~CASWDLMetaInfo();
    bool parse(UInt8 const* pData, UInt32 size, Int32& line);
    void clear();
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
