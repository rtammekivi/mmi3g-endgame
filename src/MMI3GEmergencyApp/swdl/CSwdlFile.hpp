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
    bool close();
};

#endif
