#include <string.h>

#include "swdl/CSwdlFile.hpp"
#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"

CSwdlFileIn::CSwdlFileIn()
    : mpAdapter(CASWDLFlashFileSystemAdapterTarget::getInstance()),
      mpDirectory(0),
      mpEntry(0),
      mBufferSize(4095),
      mpBuffer(0),
      mpConverted(0),
      mPosition(0),
      mEnd(0),
      mStart(0),
      mTotal(0),
      mIsFinished(0),
      mIsPlain(0),
      mIsBinary(1),
      mIsStreamOpen(0),
      mFileSize(0),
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

bool CSwdlFileIn::initStream()
{
    if (!mIsBinary && mIsPlain)
    {
        if (mIsStreamOpen)
        {
            deflateEnd(&mStream);
        }
        mStream.zalloc = 0;
        mStream.zfree = 0;
        mStream.opaque = 0;
        bool isOpen = deflateInit_(&mStream, Z_DEFAULT_COMPRESSION, ZLIB_VERSION, sizeof(z_stream)) == Z_OK;
        mIsStreamOpen = isOpen;
        return isOpen;
    }
    if (!mIsPlain && mIsBinary)
    {
        if (mIsStreamOpen)
        {
            inflateEnd(&mStream);
        }
        mStream.zalloc = 0;
        mStream.zfree = 0;
        mStream.opaque = 0;
        bool isOpen = inflateInit_(&mStream, ZLIB_VERSION, sizeof(z_stream)) == Z_OK;
        mIsStreamOpen = isOpen;
        return isOpen;
    }
    return true;
}

UInt32 CSwdlFileIn::getFileSize()
{
    UInt32 size = 0;
    char name[400];
    struct stat status;
    strcpy(name, mPath.getBuffer());
    if (retryStat(name, &status) == 0)
    {
        size = status.st_size;
    }
    else
    {
#line 342
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    return size;
}

bool CSwdlFileIn::close()
{
    bool isClosed = true;
    mAccess.unlock();
    mEnd = 0;
    mStart = 0;
    if (mpBuffer != 0)
    {
        delete[] mpBuffer;
        mpBuffer = 0;
    }
    if (mpConverted != 0)
    {
        delete[] mpConverted;
        mpConverted = 0;
    }
    mPosition = 0;
    if (!mPath.isEmpty())
    {
        isClosed = mpAdapter->close(mPath.getBuffer()) != -1;
    }
    mPath = "";
    if (!mIsBinary && mIsPlain && mIsStreamOpen)
    {
        mIsStreamOpen = false;
        isClosed = isClosed && deflateEnd(&mStream) == Z_OK;
    }
    else if (mIsBinary && !mIsPlain && mIsStreamOpen)
    {
        mIsStreamOpen = false;
        isClosed = inflateEnd(&mStream) == Z_OK && isClosed;
    }
    return isClosed;
}

CSwdlFileIn::~CSwdlFileIn()
{
    close();
}

bool CSwdlFileIn::getByte(UInt8& value)
{
    if (mpConverted == 0 || mpBuffer == 0)
    {
        return false;
    }
    bool isRead = false;
    if ((mIsBinary && mIsPlain) || (!mIsBinary && !mIsPlain))
    {
        if (mPosition < mEnd)
        {
            value = mpBuffer[mPosition - mStart];
            isRead = true;
            ++mPosition;
        }
    }
    else if (mIsFinished && mPosition >= mTotal)
    {
        if (!mIsBinary)
        {
            mIsStreamOpen = false;
            deflateEnd(&mStream);
        }
        else
        {
            mIsStreamOpen = false;
            inflateEnd(&mStream);
        }
        isRead = false;
    }
    else if (mPosition < mStream.total_out && mPosition - mStart < mBufferSize)
    {
        value = mpConverted[mPosition - mStart];
        isRead = true;
        ++mPosition;
    }
    return isRead;
}

bool CSwdlFileIn::inflateBuffer()
{
    Int32 result = 0;
    mEnd += mStart;
    mStream.next_out = mpConverted;
    mStream.avail_out = mBufferSize;
    while (mStream.avail_out != 0)
    {
        result = inflate(&mStream, Z_NO_FLUSH);
        if (result != Z_OK)
        {
            break;
        }
    }
    if (result == Z_STREAM_END)
    {
        mTotal = mStream.total_out;
        mIsFinished = result;
    }
    return result == Z_OK || result == Z_STREAM_END || result == Z_BUF_ERROR;
}

bool CSwdlFileIn::deflateBuffer()
{
    Int32 result = 0;
    mEnd += mStart;
    mStream.next_out = mpConverted;
    mStream.avail_out = mBufferSize;
    while (mStream.avail_out != 0 && mStream.avail_in != 0)
    {
        result = deflate(&mStream, Z_NO_FLUSH);
        if (result == Z_STREAM_END)
        {
            break;
        }
        if (result != Z_OK)
        {
            break;
        }
        if (mStream.avail_out != 0 && mStream.total_in < mFileSize)        {
            Int32 size = mpAdapter->read(mPath.getBuffer(), mpBuffer, mBufferSize);
            if (size == -1)
            {
                mEnd = 0;
                result = -100;
                break;
            }
            mEnd = size;
            mStream.next_in = mpBuffer;
            mStream.avail_in = size;
        }
    }
    while (mStream.avail_out != 0 && mStream.total_in >= mFileSize)
    {
        result = deflate(&mStream, Z_FINISH);
        if (result == Z_STREAM_END)
        {
            break;
        }
        if (result != Z_OK)
        {
            break;
        }
    }
    if (result == Z_STREAM_END)
    {
        mTotal = mStream.total_out;
        mIsFinished = result;
    }
    return result == Z_OK || result == Z_STREAM_END;
}

bool CSwdlFileIn::fillBuffer()
{
    bool isFilled = false;
    if ((mIsBinary && mIsPlain) || (!mIsBinary && !mIsPlain))
    {
        if (mPosition < mEnd)
        {
            isFilled = true;
        }
        else
        {
            mStart = mEnd;
            Int32 size = mpAdapter->read(mPath.getBuffer(), mpBuffer, mBufferSize);
            if (size == -1)
            {
                mEnd = 0;
                close();
                isFilled = false;
            }
            else
            {
                mEnd = size;
                if (size != 0)
                {
                    isFilled = true;
                    mEnd = mStart + size;
                }
            }
        }
    }
    else if (mStart > mPosition || mPosition >= mStream.total_out)
    {
        mStart = mStream.total_out;
        if (mStream.avail_in == 0 && mStream.total_in < mFileSize)
        {
            Int32 size = mpAdapter->read(mPath.getBuffer(), mpBuffer, mBufferSize);
            if (size == -1)
            {
                mEnd = 0;
                close();
            }
            else
            {
                mEnd = size;
                mStream.next_in = mpBuffer;
                mStream.avail_in = size;
            }
        }
        if (!mIsBinary)
        {
            isFilled = deflateBuffer();
        }
        else
        {
            isFilled = inflateBuffer();
        }
    }
    else
    {
        isFilled = true;
    }
    return isFilled;
}

bool CSwdlFileIn::readByte(UInt8& value)
{
    bool isRead = false;
    if (!mPath.isEmpty() && fillBuffer())
    {
        isRead = getByte(value);
    }
    return isRead;
}

static Int32 compareExtension(CSwdlString const& path)
{
    return path.substr(path.length() - CSwdlString(".z").length()).compare(".z", true);
}

bool CSwdlFileIn::open(CSwdlString const& path, bool isPlain, bool isBinary)
{
    if (!mPath.isEmpty())
    {
        close();
    }
    bool isVolatile = false;
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    if (isVolatile)
    {
        mAccess.lockSharedMemory();
    }
    else
    {
        mAccess.lockFlash();
    }
    CSwdlString normalized(path);
    normalized.setNarrow();
    mIsPlain = isPlain;
    mIsBinary = isBinary;
    mTotal = 0;
    mIsFinished = false;
    bool isOpen = false;
    mPosition = 0;
    mStart = 0;
    if (mpBuffer == 0)
    {
        mpBuffer = new UInt8[mBufferSize];
    }
    if (mpConverted == 0)
    {
        mpConverted = new UInt8[mBufferSize];
    }
    bool isPlainName = false;
    if (normalized.lastIndexOf(".", 0) != -1
        && normalized.substr(normalized.length() - CSwdlString(".z").length()).compare(".z", true) != 0)
    {
        isPlainName = true;
    }
    if (isPlainName)
    {
        mIsPlain = true;
    }
    if (mpBuffer != 0 && mpConverted != 0)
    {
        if (!mIsPlain
            && normalized.substr(normalized.length() - CSwdlString(".z").length()).compare(".z", true) != 0)
        {
            mPath = normalized + ".z";
        }
        else
        {
            mPath = normalized;
        }
        if (!mIsBinary && compareExtension(mPath) == 0)
        {
            mIsBinary = true;
        }
        isOpen = mpAdapter->open(mPath.getBuffer()) != -1 && initStream();
        if (isOpen)
        {
            mFileSize = getFileSize();
            Int32 size = mpAdapter->read(mPath.getBuffer(), mpBuffer, mBufferSize);
            if (size == -1)
            {
                mEnd = 0;
                isOpen = false;
            }
            else
            {
                mEnd = size;
                if (!mIsPlain && mIsBinary)
                {
                    mStream.next_in = mpBuffer;
                    mStream.avail_in = mEnd;
                    isOpen = inflateBuffer();
                }
                else if (!mIsBinary && mIsPlain)
                {
                    mStream.next_in = mpBuffer;
                    mStream.avail_in = mEnd;
                    isOpen = deflateBuffer();
                }
            }
        }
    }
    if (!isOpen)
    {
        close();
    }
    return isOpen;
}

bool CSwdlFileIn::read(void* pBuffer, Int32 size, UInt32& count)
{
    bool isRead = true;
    if (pBuffer != 0 && !mPath.isEmpty())
    {
        count = 0;
        for (Int32 i = 0; i < size; ++i)
        {
            if (!readByte(static_cast<UInt8*>(pBuffer)[i]))
            {
                break;
            }
            ++count;
        }
    }
    else
    {
        isRead = false;
    }
    return isRead;
}

bool CSwdlFileIn::isEndOfFile()
{
    bool isEnd = true;
    if (!mPath.isEmpty())
    {
        if ((mIsBinary && mIsPlain) || (!mIsBinary && !mIsPlain))
        {
            isEnd = mPosition >= mFileSize;
        }
        else
        {
            isEnd = mIsFinished && mPosition >= mTotal;
        }
    }
    return isEnd;
}

bool CSwdlFileIn::rewind()
{
    bool isDone = false;
    if (!mPath.isEmpty())
    {
        mPosition = 0;
        mStart = 0;
        mEnd = 0;
        if (initStream())
        {
            if (mpAdapter->seek(mPath.getBuffer(), 0, 0) != -1)
            {
                isDone = true;
            }
        }
    }
    return isDone;
}

bool CSwdlFileIn::seek(UInt32 offset)
{
    bool isDone = false;
    if (!mPath.isEmpty() && mIsPlain && mIsBinary)
    {
        isDone = mpAdapter->seek(mPath.getBuffer(), 0, offset) != -1;
        if (isDone)
        {
            mPosition = 0;
            mStart = offset;
            mEnd = 0;
        }
    }
    return isDone;
}

void CSwdlFileIn::openDirectory(CSwdlString const& path)
{
    bool isVolatile = false;
    if (path.startsWith("/dev/shmem/") || path.startsWith("/tmp/"))
    {
        isVolatile = true;
    }
    if (isVolatile)
    {
        mAccess.lockSharedMemory();
    }
    else
    {
        mAccess.lockFlash();
    }
    CSwdlString normalized(path);
    normalized.setNarrow();
    mpDirectory = 0;
    mpEntry = 0;
    mDirectory = normalized + "/";
    mDirectory.setNarrow();
    char name[400];
    strcpy(name, mDirectory.getBuffer());
    mpDirectory = opendir(name);
    if (mpDirectory != 0)
    {
        mpEntry = readdir(mpDirectory);
    }
}

bool CSwdlFileIn::readDirectory(CSwdlString& name, CSwdlString* pType)
{
    if (mDirectory.isEmpty())
    {
        mAccess.unlock();
        return false;
    }
    if (mpEntry != 0)
    {
        name = CSwdlString(mpEntry->d_name);
        if (pType != 0)
        {
            struct stat status;
            char path[400];
            strcpy(path, (mDirectory + name).getBuffer());
            if (retryStat(path, &status) != 0)
            {
                *pType = "ERR";
            }
            else if (S_ISDIR(status.st_mode))
            {
                *pType = "DIR";
            }
            else
            {
                *pType = "FILE";
            }
        }
        mpEntry = readdir(mpDirectory);
        if (name.compare(".", true) == 0 || name.compare("..", true) == 0)
        {
            name = "";
            return readDirectory(name, pType);
        }
        if (mpEntry == 0 && closedir(mpDirectory) != 0)
        {
            mAccess.unlock();
            return false;
        }
        return true;
    }
    mAccess.unlock();
    return false;
}

bool CSwdlFileIn::readWord(UInt16& value)
{
    UInt8 high = 0;
    if (!readByte(high))
    {
        return false;
    }
    UInt8 low = 0;
    if (!readByte(low))
    {
        return false;
    }
    value = (high << 8) | low;
    return true;
}

bool CSwdlFileIn::readLong(Int32& value)
{
    UInt16 high = 0;
    if (!readWord(high))
    {
        return false;
    }
    UInt16 low = 0;
    if (!readWord(low))
    {
        return false;
    }
    value = (high << 16) | low;
    return true;
}
