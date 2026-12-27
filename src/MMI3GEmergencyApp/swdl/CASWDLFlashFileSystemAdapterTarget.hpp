#ifndef CASWDLFLASHFILESYSTEMADAPTERTARGET_HPP
#define CASWDLFLASHFILESYSTEMADAPTERTARGET_HPP

#include <stdio.h>

#include "framework/core/containers/THBMap.hpp"
#include "swdl/CSwdlLock.hpp"
#include "swdl/CSwdlString.hpp"

class CASWDLFileSystemAdapter
{
public:
    CASWDLFileSystemAdapter();
    virtual ~CASWDLFileSystemAdapter();
    virtual Int32 create(char const* pPath) = 0;
    virtual Int32 append(char const* pPath) = 0;
    virtual Int32 open(char const* pPath) = 0;
    virtual Int32 close(char const* pPath) = 0;
    virtual Int32 openStream(char const* pPath, char const* pMode) = 0;
    virtual Int32 write(char const* pPath, void const* pBuffer, UInt32 size) = 0;
    virtual Int32 flush(char const* pPath) = 0;
    virtual Int32 read(char const* pPath, void* pBuffer, UInt32 size) = 0;
    virtual Int32 getSize(char const* pPath) = 0;
    virtual Int32 seek(char const* pPath, Int32 origin, Int32 offset) = 0;
    virtual Int32 remove(char const* pPath) = 0;
    virtual Int32 rename(char const* pFrom, char const* pTo) = 0;
    virtual Int32 renameDirectory(char const* pFrom, char const* pTo) = 0;
};

class CSwdlStringBefore
{
public:
    Int32 operator()(CSwdlString const& x, CSwdlString const& y) const;
};

class CASWDLFlashFileSystemAdapterTarget : public CASWDLFileSystemAdapter
{
private:
    THBMap<CSwdlString, FILE*, CSwdlStringBefore> mFiles;

    static CHBMutex sMutex;

    FILE* getFile(char const* pPath);
    void addFile(CSwdlString const& path, FILE* pFile);
    void removeFile(char const* pPath);
    Int32 openFile(char const* pPath, char const* pMode);

public:
    CASWDLFlashFileSystemAdapterTarget();
    virtual ~CASWDLFlashFileSystemAdapterTarget();
    virtual Int32 create(char const* pPath);
    virtual Int32 append(char const* pPath);
    virtual Int32 open(char const* pPath);
    virtual Int32 close(char const* pPath);
    virtual Int32 openStream(char const* pPath, char const* pMode);
    virtual Int32 write(char const* pPath, void const* pBuffer, UInt32 size);
    virtual Int32 flush(char const* pPath);
    virtual Int32 read(char const* pPath, void* pBuffer, UInt32 size);
    virtual Int32 getSize(char const* pPath);
    virtual Int32 seek(char const* pPath, Int32 origin, Int32 offset);
    virtual Int32 remove(char const* pPath);
    virtual Int32 rename(char const* pFrom, char const* pTo);
    virtual Int32 renameDirectory(char const* pFrom, char const* pTo);
    static CASWDLFileSystemAdapter* getInstance();
};

CSwdlString getFullPath(char const* pPath);

#endif
