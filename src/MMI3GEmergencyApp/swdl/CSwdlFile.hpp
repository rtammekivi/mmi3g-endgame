#ifndef CSWDLFILE_HPP
#define CSWDLFILE_HPP

#include "swdl/CSwdlString.hpp"

class CSwdlFileOut
{
private:
    void* mpFile;
    Int32 mData[30];

public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    bool create(CSwdlString const& path);
    bool open(CSwdlString const& path, bool append);
    bool writeLong(Int32 value);
    bool write(void const* pBuffer, UInt32 size);
    bool writeText(CSwdlString const& text);
    bool remove(CSwdlString const& path);
    bool createDirectory(CSwdlString const& path);
    bool close();
};

class CSwdlFileIn
{
private:
    void* mpFile;
    Int32 mData[40];

public:
    CSwdlFileIn();
    ~CSwdlFileIn();
    bool exists(CSwdlString const& path, bool isDirectory);
    bool isDirectory(CSwdlString const& path, bool followLink);
    bool open(CSwdlString const& path, bool readable, bool binary);
    bool readLong(Int32& value);
    bool readByte(UInt8& value);
    bool readLine(CSwdlString& line);
    bool read(void* pBuffer, UInt32 size, UInt32& count);
    bool isEndOfFile();
    Int32 getSize(CSwdlString const& path);
    void openDirectory(CSwdlString const& path);
    bool readDirectory(CSwdlString& name, CSwdlString& type);
    bool close();
};

#endif
