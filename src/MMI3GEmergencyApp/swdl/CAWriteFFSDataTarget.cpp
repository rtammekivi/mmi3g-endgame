#include <stdio.h>
#include <string.h>

#include "swdl/CSwdlFile.hpp"
#include "swdl/SwdlRetry.hpp"

CSwdlFileOut::CSwdlFileOut()
    : mpAdapter(CASWDLFlashFileSystemAdapterTarget::getInstance()),
      mBufferSize(4095),
      mpBuffer(0),
      mpCompressed(0),
      mCount(0),
      mIsPlain(0),
      mIsDeflating(0),
      mAppend(0),
      mAccess(false, false, false, false)
{
    mStream.next_in = 0;
    mStream.avail_in = 0;
    mStream.total_in = 0;
    mStream.next_out = 0;
    mStream.avail_out = 0;
    mStream.total_out = 0;
    mStream.msg = 0;
    mStream.state = 0;
    mStream.zalloc = 0;
    mStream.zfree = 0;
    mStream.opaque = 0;
    mStream.data_type = 0;
    mStream.adler = 0;
    mStream.reserved = 0;
}

CSwdlFileOut::~CSwdlFileOut()
{
    close();
}

bool CSwdlFileOut::append(CSwdlString const& path)
{
    mAppend = true;
    return open(path, true);
}

bool CSwdlFileOut::writeLong(UInt32 value)
{
    bool isWritten = true;
    if (!mPath.isEmpty()
        && !(writeByte(value >> 24) && writeByte((value & 0xff0000) >> 16) && writeByte((value & 0xff00) >> 8)
            && writeByte(value & 0xff)))
    {
        isWritten = false;
    }
    return isWritten;
}

bool CSwdlFileOut::writeLongLong(UInt64 value)
{
    bool isWritten = true;
    if (!mPath.isEmpty()
        && !(writeByte(value >> 56) && writeByte((value & 0xff000000000000ULL) >> 48)
            && writeByte((value & 0xff0000000000ULL) >> 40) && writeByte((value & 0xff00000000ULL) >> 32)
            && writeByte((value & 0xff000000ULL) >> 24) && writeByte((value & 0xff0000) >> 16)
            && writeByte((value & 0xff00) >> 8) && writeByte(value & 0xff)))
    {
        isWritten = false;
    }
    return isWritten;
}

bool CSwdlFileOut::write(void const* pBuffer, Int32 size)
{
    bool isWritten = false;
    if (pBuffer != 0 && !mPath.isEmpty())
    {
        for (Int32 i = 0; i < size; ++i)
        {
            isWritten = writeByte(static_cast<UInt8 const*>(pBuffer)[i]);
            if (!isWritten)
            {
                break;
            }
        }
    }
    return isWritten || size == 0;
}

bool CSwdlFileOut::seek(Int32 offset)
{
    bool isDone = false;
    if (!mPath.isEmpty() && mIsPlain)
    {
        isDone = mpAdapter->seek(mPath.getBuffer(), 0, offset) != -1;
        if (isDone)
        {
            mCount = 0;
        }
    }
    return isDone;
}

bool CSwdlFileOut::flush()
{
    bool isFlushed = false;
    if (mIsPlain)
    {
        isFlushed = mpAdapter->flush(mPath.getBuffer()) != -1;
    }
    return isFlushed;
}

bool CSwdlFileOut::remove(CSwdlString const& path)
{
    bool isVolatile = false;
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    CASWDLFlashAccess access(isVolatile, !isVolatile, false, false);
    CSwdlString normalized(path);
    normalized.setNarrow();
    CSwdlString fileName(normalized);
    return mpAdapter->remove(fileName.getBuffer()) != -1;
}

bool CSwdlFileOut::rename(CSwdlString const& from, CSwdlString const& to)
{
    bool isVolatile = false;
    if (from.startsWith("/dev/shmem/") || from.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    CASWDLFlashAccess access(isVolatile, !isVolatile, false, false);
    CSwdlString source(from);
    source.setNarrow();
    CSwdlString target(to);
    target.setNarrow();
    CSwdlString sourceName(source);
    CSwdlString targetName(target);
    remove(target);
    remove(targetName);
    return mpAdapter->rename(sourceName.getBuffer(), targetName.getBuffer()) != -1;
}

bool CSwdlFileOut::renameDirectory(CSwdlString const& from, CSwdlString const& to)
{
    CSwdlString source(from);
    source.setNarrow();
    CSwdlString target(to);
    target.setNarrow();
    removeDirectory(target);
    return mpAdapter->renameDirectory(source.getBuffer(), target.getBuffer()) != -1;
}

bool CSwdlFileOut::removeContents(CSwdlString const& path)
{
    bool isVolatile = false;
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    CASWDLFlashAccess access(isVolatile, !isVolatile, false, false);
    bool isRemoved = true;
    CSwdlString normalized(path);
    normalized.setNarrow();
    CSwdlFileIn* pDirectory = new CSwdlFileIn;
    if (!pDirectory->isDirectory(path, false))
    {
        delete pDirectory;
        return false;
    }
    pDirectory->openDirectory(normalized);
    CSwdlString name;
    CSwdlString type;
    while (pDirectory->readDirectory(name, &type) && isRemoved)
    {
        if (type.compare("DIR", true) == 0)
        {
            isRemoved = removeDirectory(normalized + CSwdlString::sSeparator + name);
        }
        else
        {
            isRemoved = remove((path + CSwdlString::sSeparator + name).getBuffer());
        }
    }
    delete pDirectory;
    return isRemoved;
}

bool CSwdlFileOut::createDirectory(CSwdlString const& path)
{
    bool isVolatile = false;
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    CASWDLFlashAccess access(isVolatile, !isVolatile, false, false);
    CSwdlString normalized(path);
    normalized.setNarrow();
    CSwdlFileIn file;
    if (file.isDirectory(normalized, false))
    {
        return true;
    }
    CSwdlString directory(normalized);
    char name[252];
    strcpy(name, directory.getBuffer());
    return retryMakeDirectory(name, 0755) == 0;
}

bool CSwdlFileOut::writeString(CSwdlString const& string)
{
    bool isWritten = true;
    CSwdlString text(string);
    text.setNarrow();
    if (!mPath.isEmpty())
    {
        isWritten = isWritten && writeByte(text.isWide() ? 0 : 1);
        for (UInt32 i = 0; i < text.length(); ++i)
        {
            if (text.isWide())
            {
                UInt32 character = text.getCharacter(i);
                isWritten = isWritten && writeByte(character >> 8);
                isWritten = isWritten && writeByte(character);
            }
            else
            {
                Int32 character = text.charAt(i);
                isWritten = isWritten && writeByte(character);
            }
        }
        if (text.isWide())
        {
            isWritten = isWritten && writeByte(0);
            isWritten = isWritten && writeByte(0);
        }
        else
        {
            isWritten = isWritten && writeByte(0);
        }
    }
    return isWritten;
}

bool CSwdlFileOut::seekToEnd()
{
    if (mPath.isEmpty())
    {
        return false;
    }
    return mpAdapter->seek(mPath.getBuffer(), 2, 0) != -1;
}

bool CSwdlFileOut::initDeflate()
{
    bool isOK = true;
    if (!mIsPlain)
    {
        mIsDeflating = true;
        mStream.zalloc = 0;
        mStream.zfree = 0;
        mStream.opaque = 0;
        if (deflateInit_(&mStream, Z_DEFAULT_COMPRESSION, ZLIB_VERSION, sizeof(z_stream)) != Z_OK)
        {
            isOK = false;
        }
    }
    return isOK;
}

bool CSwdlFileOut::open(CSwdlString const& path, bool isPlain)
{
    mCount = 0;
    if (mpBuffer == 0)
    {
        mpBuffer = new UInt8[mBufferSize];
    }
    if (mpCompressed == 0)
    {
        mpCompressed = new UInt8[mBufferSize];
    }
    if (!mPath.isEmpty())
    {
        close();
    }
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        mAccess.lockSharedMemory();
    }
    else
    {
        mAccess.lockFlash();
    }
    mIsPlain = isPlain;
    CSwdlString normalized(path);
    normalized.setNarrow();
    if (mIsPlain || normalized.substr(normalized.length() - 2) == ".z"
        || normalized.substr(normalized.length() - 2) == ".Z")
    {
        mPath = normalized;
    }
    else
    {
        mPath = normalized + ".z";
    }
    bool isOpen = false;
    if (mpBuffer != 0 && mpCompressed != 0 && initDeflate())
    {
        if (mAppend)
        {
            isOpen = mpAdapter->append(mPath.getBuffer()) != -1;
        }
        else
        {
            isOpen = mpAdapter->create(mPath.getBuffer()) != -1;
        }
    }
    if (!isOpen)
    {
        close();
    }
    return isOpen;
}

bool CSwdlFileOut::deflateBuffer(void* pBuffer, UInt32 size)
{
    bool isWritten = true;
    if (mIsPlain)
    {
        isWritten = mpAdapter->write(mPath.getBuffer(), pBuffer, size) != -1;
    }
    else
    {
        mStream.next_in = static_cast<UInt8*>(pBuffer);
        mStream.avail_in = size;
        UInt32 blockSize = mBufferSize;
        while (mStream.total_out < blockSize && mStream.avail_in != 0)
        {
            mStream.next_out = mpCompressed;
            mStream.avail_out = blockSize;
            if (deflate(&mStream, Z_NO_FLUSH) != Z_OK
                || mpAdapter->write(mPath.getBuffer(), mpCompressed, mStream.total_out) == -1)
            {
                isWritten = false;
                break;
            }
            mStream.total_out = 0;
        }
    }
    return isWritten;
}

bool CSwdlFileOut::writeBuffer()
{
    bool isWritten;
    if (mIsPlain)
    {
        isWritten = mpAdapter->write(mPath.getBuffer(), mpBuffer, mCount) != -1;
    }
    else
    {
        isWritten = deflateBuffer(mpBuffer, mCount);
    }
    mCount = 0;
    return isWritten;
}

bool CSwdlFileOut::flushIfFull()
{
    Int32 count = mCount;
    if (count < mBufferSize) { return true; }
 return writeBuffer();
}

bool CSwdlFileOut::writeByte(UInt8 value)
{
    if (mpBuffer != 0 && !mPath.isEmpty())
    {
        mpBuffer[mCount] = value;
        ++mCount;
        return flushIfFull();
    }
    return false;
}

bool CSwdlFileOut::finish()
{
    bool isOK = true;
    if (mIsPlain)
    {
        isOK = mpAdapter->write(mPath.getBuffer(), mpBuffer, mCount) != -1;
    }
    else
    {
        UInt32 blockSize = mBufferSize;
        mStream.next_in = mpBuffer;
        mStream.avail_in = mCount;
        while (true)
        {
            mStream.next_out = mpCompressed;
            mStream.avail_out = blockSize;
            Int32 result = deflate(&mStream, Z_FINISH);
            if (result == Z_STREAM_END)
            {
                break;
            }
            if (result != Z_OK
                || mpAdapter->write(mPath.getBuffer(), mpCompressed, mStream.total_out) == -1)
            {
                isOK = false;
                break;
            }
            mStream.total_out = 0;
        }
        if (isOK)
        {
            if (mpAdapter->write(mPath.getBuffer(), mpCompressed, mStream.total_out) == -1)
            {
                isOK = false;
            }
            else
            {
                mStream.avail_out = blockSize;
                mStream.next_out = mpCompressed;
                mIsDeflating = false;
                if (deflateEnd(&mStream) != Z_OK)
                {
                    isOK = false;
                }
            }
        }
    }
    if (mIsDeflating)
    {
        mIsDeflating = false;
        isOK = deflateEnd(&mStream) == Z_OK && isOK;
    }
    return isOK;
}

bool CSwdlFileOut::close()
{
    bool isClosed = true;
    mAccess.unlock();
    mAppend = false;
    if (!mPath.isEmpty())
    {
        bool isFinished = finish();
        bool isAdapterClosed = mpAdapter->close(mPath.getBuffer()) != -1;
        isClosed = isAdapterClosed && isFinished;
    }
    if (mpBuffer != 0)
    {
        delete[] mpBuffer;
        mpBuffer = 0;
    }
    if (mpCompressed != 0)
    {
        delete[] mpCompressed;
        mpCompressed = 0;
    }
    mPath = "";
    return isClosed;
}

bool CSwdlFileOut::removeFiles(CSwdlString const& pattern)
{
    bool isVolatile = false;
    if (pattern.startsWith("/dev/shmem/") || pattern.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    CASWDLFlashAccess access(isVolatile, !isVolatile, false, false);
    bool isRemoved = true;
    CSwdlFileIn* pDirectory = new CSwdlFileIn;
    CSwdlString path(pattern);
    path.setNarrow();
    CSwdlString directory;
    CSwdlString files;
    if (path.lastIndexOf("*", 0) != -1 || path.lastIndexOf("?", 0) != -1)
    {
        Int32 position = path.lastIndexOf(CSwdlString::sSeparator);
        if (position != -1)
        {
            directory = path.substr(0, position);
            files = path.substr(position + 1);
        }
        else
        {
            files = path;
        }
    }
    else if (pDirectory->isDirectory(path, false))
    {
        directory = path;
    }
    else
    {
        Int32 position = path.lastIndexOf(CSwdlString::sSeparator);
        if (position != -1)
        {
            directory = path.substr(0, position);
            files = path.substr(position + 1);
        }
        else
        {
            files = path;
        }
    }
    if (directory.isEmpty())
    {
        delete pDirectory;
        return false;
    }
    if (!directory.endsWith(CSwdlString::sSeparator))
    {
        directory += CSwdlString::sSeparator;
    }
    if (files.isEmpty())
    {
        files = "*";
    }
    if (!pDirectory->isDirectory(directory, false))
    {
        delete pDirectory;
        return false;
    }
    printf("CAWriteFFSDataTarget::removeFiles: <%s> <%s>\n", directory.getBuffer(), files.getBuffer());
    pDirectory->openDirectory(directory);
    CSwdlString name;
    CSwdlString type;
    while (pDirectory->readDirectory(name, &type) && isRemoved)
    {
        if (type.compare("DIR", true) != 0)
        {
            if (matches(name, files))
            {
                isRemoved = remove((directory + name).getBuffer());
            }
        }
    }
    delete pDirectory;
    return isRemoved;
}
