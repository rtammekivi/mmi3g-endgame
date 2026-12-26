#ifndef GIRCTYPES_HPP
#define GIRCTYPES_HPP

#include "framework/core/tscontainers/CHBBuffer.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

namespace GIrc
{
class CFileContents
{
public:
    char* mpFirst;
private:
    char* mpCurrent;
    char* mpLast;
public:
    CFileContents(char const*);
    CFileContents(char*, size_t);
    ~CFileContents();
    Int32 scanLine(char*, char*);
    Int32 read(UInt8*, size_t);
private:
    CFileContents();
};

struct CGIrcOStream
{
    virtual Int32 writeBuffer(UInt8 const*, Int32) = 0;
    Int32 writeMOST(CHBString const&);
    Int32 writeMOST(CHBBuffer&, UInt32);
    Int32 writeMOST(UInt8);
    Int32 writeMOST(Int8);
    Int32 writeMOST(UInt16);
    Int32 writeMOST(UInt32);
    Int32 writeMOST(UInt64);
    Int32 writeMOST(Int32);
    Int32 write(CHBString const&);
    Int32 write(UInt8);
    Int32 write(UInt16);
    Int32 write(UInt32);
    Int32 write(UInt64);
};

struct CGIrcIStream
{
    virtual Int32 readBuffer(UInt8*, Int32) = 0;
    Int32 readMOST(CHBString&);
    Int32 readMOST(CHBBuffer&, UInt32);
    Int32 readMOST(char*, UInt16);
    Int32 readMOST(UInt8&);
    Int32 readMOST(Int8&);
    Int32 readMOST(UInt16&);
    Int32 readMOST(UInt32&);
    Int32 readMOST(UInt64&);
    Int32 readMOST(Int32&);
    Int32 read(CHBString&);
    Int32 read(char*, UInt16);
    Int32 read(UInt8&);
    Int32 read(UInt16&);
    Int32 read(UInt32&);
    Int32 read(UInt64&);
};

inline Int32 CGIrcIStream::read(UInt16& value)
{
    return readBuffer(reinterpret_cast<UInt8*>(&value), sizeof(value));
}

class CGIrcBufferOStream : public CGIrcOStream
{
protected:
    UInt8* mBuffer;
    UInt32 mSize;
    UInt32 mCap;
public:
    CGIrcBufferOStream();
    virtual ~CGIrcBufferOStream();
    void reset();
    UInt8 const* getData();
    UInt32 getAvailableBytes();
    virtual Int32 writeBuffer(UInt8 const*, Int32);
};

class CGIrcFileIOStream : public CGIrcOStream, public CGIrcIStream
{
protected:
    Int32 mi32FH;
    CFileContents* mpFileContents;
    CHBBuffer* mpbuffer;
    UInt32 mbuffersize;
public:
    CGIrcFileIOStream();
    CGIrcFileIOStream(Int32);
    virtual ~CGIrcFileIOStream();
    enum OpenFlag { OF_Read = 0, OF_Write = 1, OF_ReadWrite = 2 };
    bool open(char const*, OpenFlag, bool);
    void close();
    void unlink(char const*);
    bool exists(char const*);
    virtual Int32 readBuffer(UInt8*, Int32);
    virtual Int32 writeBuffer(UInt8 const*, Int32);
};

}

#endif
