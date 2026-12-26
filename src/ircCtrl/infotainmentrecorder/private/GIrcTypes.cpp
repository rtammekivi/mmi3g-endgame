#include <alloca.h>
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "framework/core/base/HBMemUtilities.hpp"
#include "infotainmentrecorder/GIrcTypes.hpp"
#include "infotainmentrecorder/private/IrcUtil.hpp"

namespace GIrc
{
UInt32 writeCacheSize = 300 * 1024;

CFileContents::CFileContents(char const* path)
    : mpFirst(0), mpCurrent(0), mpLast(0)
{
    Int32 fd;
    do
    {
        fd = ::open(path, O_RDONLY);
    } while (fd == -1 && errno == EINTR);
    if (fd == -1)
    {
        if (gi32VerboseLevel > 0) printError("Can't open file '%s'\n", path);
        return;
    }
    ssize_t rc;
    size_t fsize;
    struct stat buf;
    rc = fstat(fd, &buf);
    fsize = buf.st_size;
    if (rc == -1)
    {
        if (gi32VerboseLevel > 0) printError("Can't get file size of file '%s'\n", path);
        ::close(fd);
        return;
    }
    char* pBuffer = new char[fsize];
    if (!pBuffer)
    {
        if (gi32VerboseLevel > 0) printError("Can't get memory\n");
        ::close(fd);
        return;
    }
    do
    {
        rc = ::read(fd, pBuffer, fsize);
    } while (rc == -1 && errno == EINTR);
    if (rc != static_cast<ssize_t>(fsize))
    {
        if (gi32VerboseLevel > 0) printError("Can't get file contents of file '%s'\n", path);
        delete[] pBuffer;
        ::close(fd);
        return;
    }
    ::close(fd);
    mpFirst = pBuffer;
    mpCurrent = pBuffer;
    mpLast = pBuffer + fsize - 1;
}

CFileContents::CFileContents(char* pBuffer, size_t nbytes)
    : mpFirst(pBuffer), mpCurrent(pBuffer), mpLast(pBuffer + nbytes - 1)
{
}

CFileContents::~CFileContents()
{
    if (mpFirst)
    {
        delete[] mpFirst;
    }
}

Int32 CFileContents::scanLine(char* name, char* value)
{
    if (mpCurrent >= mpLast)
    {
        return -1;
    }
    sscanf(mpCurrent, "%s = %[^\n]", name, value);
    while (mpCurrent < mpLast && *mpCurrent != '\n')
    {
        ++mpCurrent;
    }
    if (mpCurrent < mpLast)
    {
        ++mpCurrent;
    }
    return 0;
}

Int32 CFileContents::read(UInt8* buffer, size_t size)
{
    if (mpFirst)
    {
        size_t bytesLeft = mpLast - mpCurrent + 1;
        size_t bytes2cpy = bytesLeft <= size ? bytesLeft : size;
        if (bytes2cpy > 0)
        {
            memcpy(buffer, mpCurrent, bytes2cpy);
            mpCurrent += bytes2cpy;
        }
        return bytes2cpy;
    }
    return 0;
}

Int32 CGIrcOStream::writeMOST(UInt8 value)
{
    return writeBuffer(&value, sizeof(value));
}

Int32 CGIrcOStream::writeMOST(Int8 value)
{
    return writeBuffer(reinterpret_cast<UInt8 const*>(&value), sizeof(value));
}

Int32 CGIrcOStream::writeMOST(UInt16 value)
{
    UInt16 mostValue;
    HBMemUtilities::writeBigEndian(&mostValue, value);
    return writeBuffer(reinterpret_cast<UInt8 const*>(&mostValue), sizeof(mostValue));
}

Int32 CGIrcOStream::writeMOST(UInt32 value)
{
    UInt32 mostValue;
    HBMemUtilities::writeBigEndian(&mostValue, value);
    return writeBuffer(reinterpret_cast<UInt8 const*>(&mostValue), sizeof(mostValue));
}

Int32 CGIrcOStream::writeMOST(Int32 value)
{
    Int32 mostValue;
    HBMemUtilities::writeBigEndian(&mostValue, value);
    return writeBuffer(reinterpret_cast<UInt8 const*>(&mostValue), sizeof(mostValue));
}

Int32 CGIrcOStream::writeMOST(UInt64 value)
{
    Int32 size = writeMOST(static_cast<UInt32>(value >> 32));
    size += writeMOST(static_cast<UInt32>(value));
    return size;
}

Int32 CGIrcOStream::writeMOST(CHBString const& buffer)
{
    Int32 ret, size = buffer.getBufferLength() + 1;
    ret = writeBuffer(reinterpret_cast<UInt8 const*>(buffer.getBuffer()), size > 255 ? 255 : size);
    if (size > 255)
    {
        ret += writeBuffer(reinterpret_cast<UInt8 const*>(""), 1);
    }
    return ret;
}

Int32 CGIrcOStream::writeMOST(CHBBuffer& buffer, UInt32 size)
{
    UInt32 NofWrittenBytes;
    UInt8* temp;
    temp = new UInt8[size];
    if (!temp)
    {
        if (gi32VerboseLevel > 0) printLog("GIrcTypes.cpp: writeMOST(CHBBuffer): Not enough memory\n");
        return 0;
    }
    buffer.copyFrom(temp, size, 0);
    NofWrittenBytes = writeBuffer(temp, size);
    delete temp;
    return NofWrittenBytes;
}

Int32 CGIrcIStream::readMOST(UInt8& value)
{
    return readBuffer(&value, sizeof(value));
}

Int32 CGIrcIStream::readMOST(Int8& value)
{
    return readBuffer(reinterpret_cast<UInt8*>(&value), sizeof(value));
}

Int32 CGIrcIStream::readMOST(UInt16& value)
{
    UInt16 mostValue;
    Int32 resultSize = readBuffer(reinterpret_cast<UInt8*>(&mostValue), sizeof(mostValue));
    value = HBMemUtilities::readBigEndian(&mostValue);
    return resultSize;
}

Int32 CGIrcIStream::readMOST(UInt32& value)
{
    UInt32 mostValue;
    Int32 resultSize = readBuffer(reinterpret_cast<UInt8*>(&mostValue), sizeof(mostValue));
    value = HBMemUtilities::readBigEndian(&mostValue);
    return resultSize;
}

Int32 CGIrcIStream::readMOST(Int32& value)
{
    Int32 mostValue;
    Int32 resultSize = readBuffer(reinterpret_cast<UInt8*>(&mostValue), sizeof(mostValue));
    value = HBMemUtilities::readBigEndian(&mostValue);
    return resultSize;
}

Int32 CGIrcIStream::readMOST(UInt64& value)
{
    UInt32 lowValue = 0;
    UInt32 highValue = 0;
    Int32 size = readMOST(highValue);
    size += readMOST(lowValue);
    value = (static_cast<UInt64>(highValue) << 32) + lowValue;
    return size;
}

Int32 CGIrcIStream::readMOST(CHBString& buffer)
{
    char tempBuffer[256];
    Int32 size = readMOST(tempBuffer, sizeof(tempBuffer));
    buffer = tempBuffer;
    return size;
}

Int32 CGIrcIStream::readMOST(CHBBuffer& buffer, UInt32 size)
{
    UInt8* temp;
    UInt32 NofReadBytes;
    temp = new UInt8[size];
    if (!temp)
    {
        if (gi32VerboseLevel > 0) printLog("GIrcTypes.cpp: readMOST(CHBBuffer): Not enough memory\n");
        return 0;
    }
    NofReadBytes = readBuffer(temp, size);
    buffer.copyTo(temp, NofReadBytes < size ? NofReadBytes : size, 0);
    delete temp;
    return NofReadBytes;
}

Int32 CGIrcIStream::readMOST(char* buffer, UInt16 bufferSize)
{
    Int32 size = -1;
    if (buffer != 0 && bufferSize != 0)
    {
        size = 0;
        --bufferSize;
        while (readBuffer(reinterpret_cast<UInt8*>(buffer), 1) > 0)
        {
            ++size;
            if (*buffer == 0)
            {
                return size;
            }
            if (bufferSize == 0)
            {
                break;
            }
            --bufferSize;
            ++buffer;
        }
        *buffer = 0;
    }
    return size;
}

CGIrcBufferOStream::CGIrcBufferOStream()
    : mBuffer(0), mSize(0), mCap(0)
{
}

CGIrcBufferOStream::~CGIrcBufferOStream()
{
    if (mBuffer)
    {
        delete[] mBuffer;
    }
}

Int32 CGIrcBufferOStream::writeBuffer(UInt8 const* buffer, Int32 size)
{
    if (buffer)
    {
        if (mSize + size > mCap)
        {
            UInt32 newCap = mCap + 1024 > mSize + size ? mCap + 1024 : mSize + size;
            UInt8* newBuffer = new UInt8[newCap];
            if (!newBuffer)
            {
                return -1;
            }
            if (mBuffer)
            {
                memcpy(newBuffer, mBuffer, mSize);
                delete[] mBuffer;
            }
            mBuffer = newBuffer;
            mCap = newCap;
        }
        if (mBuffer)
        {
            memcpy(mBuffer + mSize, buffer, size);
            mSize += size;
            return size;
        }
    }
    return 0;
}

CGIrcFileIOStream::CGIrcFileIOStream()
    : mi32FH(-1), mpFileContents(0), mpbuffer(0), mbuffersize(0)
{
}

CGIrcFileIOStream::CGIrcFileIOStream(Int32 fileHandle)
    : mi32FH(fileHandle), mpFileContents(0), mpbuffer(0), mbuffersize(0)
{
}

CGIrcFileIOStream::~CGIrcFileIOStream()
{
    if (mpFileContents)
    {
        delete mpFileContents;
        mpFileContents = 0;
    }
    if (mpbuffer)
    {
        delete mpbuffer;
        mpbuffer = 0;
    }
    mbuffersize = 0;
}

bool CGIrcFileIOStream::open(char const* fileName, OpenFlag flag, bool useRamBuffer)
{
    Int32 iflags = O_RDONLY;
    if (flag == OF_Write)
    {
        do
        {
            mi32FH = ::creat(fileName, 0644);
        } while (mi32FH == -1 && errno == EINTR);
        if (mi32FH == -1 && (errno == ENOENT || errno == ENOTDIR))
        {
            if (gi32VerboseLevel > 3) printLog("path %s does not exist\n", fileName);
            size_t len;
            char *cop, *end, *start, *loc;
            char const* delim = "/";
            len = strlen(fileName);
            cop = static_cast<char*>(alloca(len + 1));
            if (cop)
            {
                if (gi32VerboseLevel > 3) printLog("allocated %d bytes for copy\n", len);
                struct stat buf;
                start = cop;
                end = cop + len;
                strcpy(start, fileName);
                do
                {
                    loc = strsep(&cop, delim);
                    if (cop && cop != end)
                    {
                        if (gi32VerboseLevel > 3) printLog("testing prefix %s\n", start);
                        if (stat(start, &buf) == -1)
                        {
                            if (gi32VerboseLevel > 3) printLog("%s doesn't exist try to create\n", start);
                            if (mkdir(start, 0644) == 0)
                            {
                                if (gi32VerboseLevel > 3) printLog("success!\n");
                            }
                        }
                        else if (!S_ISDIR(buf.st_mode))
                        {
                            if (gi32VerboseLevel > 3) printLog("%s exists, but is no directory\n", start);
                        }
                        cop[-1] = '/';
                    }
                } while (cop);
                do
                {
                    mi32FH = ::creat(fileName, 0644);
                } while (mi32FH == -1 && errno == EINTR);
            }
        }
        mpbuffer = new CHBBuffer(writeCacheSize);
        if (!mpbuffer)
        {
            if (gi32VerboseLevel > 0) printError("CGIrcFileIOStream(): Error Could not allocate cache for writing file\n");
        }
        else
        {
            if (gi32VerboseLevel > 7) printLog("CGIrcFileIOStream(): allocated cache for writing file\n");
        }
    }
    else
    {
        if (flag == OF_ReadWrite)
        {
            iflags = O_RDWR;
        }
        else if (useRamBuffer)
        {
            mpFileContents = new CFileContents(fileName);
            return mpFileContents && mpFileContents->mpFirst;
        }
        do
        {
            mi32FH = ::open(fileName, iflags, 0644);
        } while (mi32FH == -1 && errno == EINTR);
    }
    return mi32FH != -1;
}

int ircFileClose(int fd)
{
    Int32 rc;
    do
    {
        rc = ::close(fd);
    } while (rc == -1 && errno == EINTR);
    return rc;
}

void CGIrcFileIOStream::unlink(char const* fileName)
{
    if (exists(fileName))
    {
        Int32 rc = ::unlink(fileName);
        Int32 errorCode = errno;
        if (rc == 0)
        {
            if (gi32VerboseLevel > 3) printLog("Removed logfile %s\n", fileName);
        }
        else if (rc == -1)
        {
            if (gi32VerboseLevel > 0) printLog("Could not remove logfile %s - errorCode: %d\n", fileName, errorCode);
        }
    }
}

bool CGIrcFileIOStream::exists(char const* fileName)
{
    bool fileExists = false;
    struct stat buf;
    if (stat(fileName, &buf) == 0)
    {
        fileExists = true;
    }
    if (gi32VerboseLevel > 3) printLog("CGIrcFileIOStream::exists(%s) returns %s\n", fileName, fileExists ? "true" : "false");
    return fileExists;
}

void ircFlushCache(int fd, CHBBuffer& cache, UInt32 buffersize)
{
    Int32 tmpErrno;
    Int32 rc;
    UInt32 bytesWritten = 0;
    UInt32 count = 0;
    UInt8 const* pBuffer = static_cast<UInt8 const*>(cache.getBuffer());
    if (gi32VerboseLevel > 7) printLog("close: write %d bytes from cache to file %d\n", buffersize, fd);
    do
    {
        tmpErrno = 0;
        rc = ::write(fd, pBuffer + bytesWritten, buffersize - bytesWritten);
        if (rc > 0)
        {
            bytesWritten += rc;
        }
        else if (rc < 0)
        {
            ++count;
            tmpErrno = errno;
        }
    } while (bytesWritten < buffersize && count < 10 && tmpErrno == EINTR);
    if (bytesWritten < buffersize)
    {
        if (gi32VerboseLevel > 0)
            printError("CGIrcFileIOStream(): Error flushing cache to file: %d of %d bytes written\n", bytesWritten, buffersize);
    }
}

void CGIrcFileIOStream::close()
{
    if (mpbuffer)
    {
        ircFlushCache(mi32FH, *mpbuffer, mbuffersize);
        delete mpbuffer;
        mpbuffer = 0;
    }
    mbuffersize = 0;
    if (mi32FH != -1)
    {
        ircFileClose(mi32FH);
        mi32FH = -1;
    }
    if (mpFileContents)
    {
        delete mpFileContents;
        mpFileContents = 0;
    }
}

Int32 CGIrcFileIOStream::readBuffer(UInt8* buffer, Int32 size)
{
    if (buffer)
    {
        if (mpFileContents)
        {
            return mpFileContents->read(buffer, size);
        }
        Int32 actRead;
        Int32 sumRead = 0;
        Int32 tmpErrno;
        do
        {
            tmpErrno = 0;
            actRead = ::read(mi32FH, buffer + sumRead, size);
            if (actRead < 0)
            {
                tmpErrno = errno;
            }
            else
            {
                sumRead += actRead;
                size -= actRead;
            }
        } while (sumRead < size && actRead != 0 && (tmpErrno == EINTR || tmpErrno == 0));
        return sumRead;
    }
    return 0;
}

Int32 CGIrcFileIOStream::writeBuffer(UInt8 const* buffer, Int32 size)
{
    Int32 actWritten;
    Int32 tmpErrno;
    UInt32 count = 0;
    if (mpbuffer)
    {
        Int32 cached = mpbuffer->copyTo(buffer, size, mbuffersize);
        mbuffersize += cached;
        return cached;
    }
    if (gi32VerboseLevel > 7) printLog("writeBuffer: write to file %d\n", mi32FH);
    do
    {
        tmpErrno = 0;
        actWritten = ::write(mi32FH, buffer, size);
        if (actWritten < 0)
        {
            ++count;
            tmpErrno = errno;
        }
    } while (count < 10 && tmpErrno == EINTR);
    if (actWritten < size)
    {
        if (gi32VerboseLevel > 0)
            printError("CGIrcFileIOStream(): Error writing to file: %d of %d bytes written\n", actWritten, size);
    }
    return actWritten;
}
}
