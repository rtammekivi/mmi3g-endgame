#ifndef CSWDLFLASH_HPP
#define CSWDLFLASH_HPP

#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

class CSwdlFlash
{
private:
    CHBString mDevice;
    CHBString mTempFile;

    static Int16 sNumFlashes;
    static UInt32 sFlashSize;
    static UInt32 sSectorSize;

    bool readArrayInfo();

public:
    enum ECommand
    {
        READ = 10,
        WRITE = 12
    };

    CSwdlFlash();
    ~CSwdlFlash();
    Int32 access(Int32 command, UInt32 address, UInt32 size, void* pBuffer);
    UInt32 getFlashSize();
    UInt32 getSectorSize();
};

class CSwdlFlashParam
{
private:
    Int32 mMode;
    UInt32 mAddress;
    UInt32 mSize;
    UInt8* mpBuffer;
    Int32 mCheckImages;
    THBVector<UInt32> mChecksums;

public:
    enum EMode
    {
        ERASE = 0,
        PROGRAM = 1,
        VERIFY = 2
    };

    CSwdlFlashParam(Int32 mode, UInt32 address, UInt32 size, UInt8* pBuffer, THBVector<UInt32> const* pChecksums,
        Int32 checkImages);
    CSwdlFlashParam(CSwdlFlashParam const& param);
    virtual ~CSwdlFlashParam();
    THBVector<UInt32> const& getChecksums() const { return mChecksums; }
    HBOSTypes::ThreadContextID start(char const* pThreadName);
};

class CSwdlCrc32
{
private:
    void* mpTable;
    bool mReflected;
    UInt32 mValue;

public:
    CSwdlCrc32(bool reflected);
    ~CSwdlCrc32();
    void add(UInt8 value);
    UInt32 getValue() const { return mValue; }
};

class CSwdlBuffer
{
private:
    UInt8* mpData;
    bool mIsArray;

public:
    CSwdlBuffer(UInt8* pData, bool isArray);
    ~CSwdlBuffer();
    UInt8* get() const;
};

UInt32 getUInt32(CSwdlBuffer const& buffer, UInt32 offset);

#endif
