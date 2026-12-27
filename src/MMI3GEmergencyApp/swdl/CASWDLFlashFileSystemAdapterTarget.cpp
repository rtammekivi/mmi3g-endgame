#include <string.h>

#include "swdl/CASWDLFlashFileSystemAdapterTarget.hpp"
#include "swdl/SwdlRetry.hpp"

CHBMutex CASWDLFlashFileSystemAdapterTarget::sMutex(true, false);

Int32 CSwdlStringBefore::operator()(CSwdlString const& x, CSwdlString const& y) const
{
    return strcmp(y.getBuffer(), x.getBuffer());
}

CASWDLFlashFileSystemAdapterTarget::CASWDLFlashFileSystemAdapterTarget()
{
}

CASWDLFlashFileSystemAdapterTarget::~CASWDLFlashFileSystemAdapterTarget()
{
}

FILE* CASWDLFlashFileSystemAdapterTarget::getFile(char const* pPath)
{
    CSwdlLock lock(sMutex);
    CSwdlString path(getFullPath(pPath));
    Int32 position = mFiles.find(path);
    if (position == -1)
    {
        return 0;
    }
    return mFiles.getValue(position);
}

void CASWDLFlashFileSystemAdapterTarget::addFile(CSwdlString const& path, FILE* pFile)
{
    CSwdlLock lock(sMutex);
    mFiles.insert(path, pFile);
}

Int32 CASWDLFlashFileSystemAdapterTarget::create(char const* pPath)
{
    return openFile(pPath, "wb");
}

Int32 CASWDLFlashFileSystemAdapterTarget::append(char const* pPath)
{
    return openFile(pPath, "ab");
}

Int32 CASWDLFlashFileSystemAdapterTarget::open(char const* pPath)
{
    return openFile(pPath, "rb");
}

Int32 CASWDLFlashFileSystemAdapterTarget::openStream(char const* pPath, char const* pMode)
{
    return -1;
}

Int32 CASWDLFlashFileSystemAdapterTarget::getSize(char const* pPath)
{
    return -1;
}

Int32 CASWDLFlashFileSystemAdapterTarget::close(char const* pPath)
{
    FILE* pFile = getFile(pPath);
    if (pFile == 0)
    {
        return -1;
    }
    removeFile(pPath);
    return retryCloseFile(pFile) == 0 ? 1 : -1;
}

Int32 CASWDLFlashFileSystemAdapterTarget::flush(char const* pPath)
{
    FILE* pFile = getFile(pPath);
    if (pFile == 0)
    {
        return -1;
    }
    if (retryFlushFile(pFile) != 0) { return -1; }
 return 0;
}

Int32 CASWDLFlashFileSystemAdapterTarget::read(char const* pPath, void* pBuffer, UInt32 size)
{
    FILE* pFile = getFile(pPath);
    if (pFile == 0)
    {
        return -1;
    }
    Int32 count = retryReadFile(pBuffer, 1, size, pFile);
    if (ferror(pFile) != 0)
    {
        return -1;
    }
    return count;
}

Int32 CASWDLFlashFileSystemAdapterTarget::seek(char const* pPath, Int32 origin, Int32 offset)
{
    FILE* pFile = getFile(pPath);
    if (pFile == 0)
    {
        return -1;
    }
    Int32 whence;
    if (origin == 0)
    {
        whence = SEEK_SET;
    }
    else if (origin == 1)
    {
        whence = SEEK_CUR;
    }
    else if (origin == 2)
    {
        whence = SEEK_END;
    }
    else
    {
        return -1;
    }
    if (retrySeekFile(pFile, offset, whence) != 0)
    {
        return -1;
    }
    Int32 position = retryTellFile(pFile);
    if (position == -1)
    {
        return -1;
    }
    return position;
}
