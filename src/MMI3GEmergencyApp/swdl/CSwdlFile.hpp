#ifndef CSWDLFILE_HPP
#define CSWDLFILE_HPP

#include <dirent.h>

#include "swdl/CASWDLFlashAccess.hpp"
#include "swdl/CASWDLFlashFileSystemAdapterTarget.hpp"
#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlVector.hpp"
#include "swdl/SwdlZip.hpp"


class CSwdlDataTarget
{
public:
    CSwdlDataTarget();
    virtual bool open(CSwdlString const& path, bool isPlain) = 0;
    virtual bool append(CSwdlString const& path) = 0;
    virtual bool close() = 0;
    virtual bool writeByte(UInt8 value) = 0;
    virtual bool writeWord(UInt16 value);
    virtual bool writeVector(CSwdlVector<UInt8> const& data);
    virtual bool writeLong(UInt32 value) = 0;
    virtual bool writeLongLong(UInt64 value) = 0;
    virtual bool writeString(CSwdlString const& string) = 0;
    virtual bool writeText(CSwdlString const& text);
    virtual bool write(void const* pBuffer, Int32 size) = 0;
    virtual bool seek(Int32 offset) = 0;
    virtual bool flush() = 0;
    virtual bool remove(CSwdlString const& path) = 0;
    virtual bool rename(CSwdlString const& from, CSwdlString const& to) = 0;
    virtual bool removeFiles(CSwdlString const& pattern) = 0;
    virtual bool renameDirectory(CSwdlString const& from, CSwdlString const& to) = 0;
    virtual bool removeDirectory(CSwdlString const& path) = 0;
    virtual bool removeContents(CSwdlString const& path) = 0;
    virtual bool createDirectory(CSwdlString const& path) = 0;
    virtual bool createPath(CSwdlString const& path);
    virtual bool create(CSwdlString const& path);
    virtual bool seekToEnd() = 0;
    virtual ~CSwdlDataTarget();
};

class CSwdlFileOut : public CSwdlDataTarget
{
private:
    CASWDLFileSystemAdapter* mpAdapter;
    CSwdlString mPath;
    Int16 mBufferSize;
    UInt8* mpBuffer;
    UInt8* mpCompressed;
    Int16 mCount;
    Int32 mIsPlain;
    Int32 mIsDeflating;
    z_stream mStream;
    Int32 mAppend;
    CASWDLFlashAccess mAccess;

    bool initDeflate();
    bool deflateBuffer(void* pBuffer, UInt32 size);
    bool writeBuffer();
    bool flushIfFull();
    bool finish();
    bool matches(CSwdlString const& name, CSwdlString const& pattern) const;

public:
    CSwdlFileOut();
    virtual bool open(CSwdlString const& path, bool isPlain);
    virtual bool append(CSwdlString const& path);
    virtual bool close();
    virtual bool writeByte(UInt8 value);
    virtual bool writeLong(UInt32 value);
    virtual bool writeLongLong(UInt64 value);
    virtual bool writeString(CSwdlString const& string);
    virtual bool write(void const* pBuffer, Int32 size);
    virtual bool seek(Int32 offset);
    virtual bool flush();
    virtual bool remove(CSwdlString const& path);
    virtual bool rename(CSwdlString const& from, CSwdlString const& to);
    virtual bool removeFiles(CSwdlString const& pattern);
    virtual bool renameDirectory(CSwdlString const& from, CSwdlString const& to);
    virtual bool removeDirectory(CSwdlString const& path);
    virtual bool removeContents(CSwdlString const& path);
    virtual bool createDirectory(CSwdlString const& path);
    virtual bool seekToEnd();
    virtual ~CSwdlFileOut();
};

class CSwdlDataSource
{
public:
    CSwdlDataSource();
    virtual bool open(CSwdlString const& path, bool isPlain, bool isBinary) = 0;
    virtual bool close() = 0;
    virtual bool readByte(UInt8& value) = 0;
    virtual bool readWord(UInt16& value) = 0;
    virtual bool readVector(CSwdlVector<UInt8>& data);
    virtual bool readLong(Int32& value) = 0;
    virtual bool readLongLong(UInt64& value) = 0;
    virtual bool readString(CSwdlString& string) = 0;
    virtual bool readLine(CSwdlString& line) = 0;
    virtual bool read(void* pBuffer, Int32 size, UInt32& count) = 0;
    virtual bool isEndOfFile() = 0;
    virtual bool rewind() = 0;
    virtual bool seek(UInt32 offset) = 0;
    virtual void openDirectory(CSwdlString const& path) = 0;
    virtual bool readDirectory(CSwdlString& name, CSwdlString* pType) = 0;
    virtual bool exists(CSwdlString const& path, bool followLink) = 0;
    virtual bool isDirectory(CSwdlString const& path, bool followLink) = 0;
    virtual Int32 getSize(CSwdlString const& path) = 0;
    virtual ~CSwdlDataSource();
};

class CSwdlFileIn : public CSwdlDataSource
{
private:
    CASWDLFileSystemAdapter* mpAdapter;
    CSwdlString mPath;
    CSwdlString mDirectory;
    DIR* mpDirectory;
    dirent* mpEntry;
    UInt16 const mBufferSize;
    UInt8* mpBuffer;
    UInt8* mpConverted;
    UInt32 mPosition;
    UInt32 mEnd;
    UInt32 mStart;
    UInt32 mTotal;
    Int32 mIsFinished;
    z_stream mStream;
    Int32 mIsPlain;
    Int32 mIsBinary;
    Int32 mIsStreamOpen;
    UInt32 mFileSize;
    CASWDLFlashAccess mAccess;

    bool initStream();
    UInt32 getFileSize();
    bool getByte(UInt8& value);
    bool inflateBuffer();
    bool deflateBuffer();
    bool fillBuffer();

public:
    CSwdlFileIn();
    virtual bool open(CSwdlString const& path, bool isPlain, bool isBinary);
    virtual bool close();
    virtual bool readByte(UInt8& value);
    virtual bool readWord(UInt16& value);
    virtual bool readLong(Int32& value);
    virtual bool readLongLong(UInt64& value);
    virtual bool readString(CSwdlString& string);
    virtual bool readLine(CSwdlString& line);
    virtual bool read(void* pBuffer, Int32 size, UInt32& count);
    virtual bool isEndOfFile();
    virtual bool rewind();
    virtual bool seek(UInt32 offset);
    virtual void openDirectory(CSwdlString const& path);
    virtual bool readDirectory(CSwdlString& name, CSwdlString* pType);
    virtual bool exists(CSwdlString const& path, bool followLink);
    virtual bool isDirectory(CSwdlString const& path, bool followLink);
    virtual Int32 getSize(CSwdlString const& path);
    virtual ~CSwdlFileIn();
};

#endif
