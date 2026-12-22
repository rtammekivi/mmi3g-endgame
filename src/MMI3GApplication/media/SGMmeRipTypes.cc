/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct CRipFileFormat {
    CRipFileFormat &operator=(const CRipFileFormat &other) __asm__("FUN_08f73c12");
    bool operator==(const CRipFileFormat &other) const __asm__("FUN_08f73c3e");
    unsigned char type;
    int bitRate;
    int sampleRate;
    unsigned short flags;
};

CRipFileFormat &CRipFileFormat::operator=(const CRipFileFormat &other)
{
    if (this != &other) {
        type = other.type;
        bitRate = other.bitRate;
        sampleRate = other.sampleRate;
        flags = other.flags;
    }
    return *this;
}

bool CRipFileFormat::operator==(const CRipFileFormat &other) const
{
    if (type == other.type && bitRate == other.bitRate && sampleRate == other.sampleRate && flags == other.flags)
        return true;
    return false;
}

struct CRipSession {
    bool operator==(const CRipSession &other) const __asm__("FUN_08f73fbc");
    int id;
};

struct CRipEvent {
    bool operator==(const CRipEvent &other) const __asm__("FUN_08f73fd4");
    CRipSession session;
    int event;
    int result;
};

bool CRipEvent::operator==(const CRipEvent &other) const
{
    bool equal = true;
    if (this != &other)
        equal = session == other.session && event == other.event && result == other.result;
    return equal;
}

struct CRipRequest {
    bool operator==(const CRipRequest &other) const __asm__("FUN_08f7401c");
    int type;
    int state;
    int priority;
    CRipSession session;
    int startMode;
    int mode;
};

bool CRipRequest::operator==(const CRipRequest &other) const
{
    bool equal = true;
    if (this != &other)
        equal = type == other.type && state == other.state && priority == other.priority
            && session == other.session && startMode == other.startMode && mode == other.mode;
    return equal;
}

struct CRipStatistics {
    bool operator==(const CRipStatistics &other) const __asm__("FUN_08f7415c");
    long long fileId;
    long long folderId;
    long long storeId;
    int filesDone;
    int filesTotal;
    long long bytesDone;
    long long bytesTotal;
    int percent;
};

bool CRipStatistics::operator==(const CRipStatistics &other) const
{
    bool equal = true;
    if (this != &other)
        equal = fileId == other.fileId && folderId == other.folderId && storeId == other.storeId
            && filesDone == other.filesDone && filesTotal == other.filesTotal && bytesDone == other.bytesDone
            && bytesTotal == other.bytesTotal && percent == other.percent;
    return equal;
}

struct CRipFile {
    bool operator==(const CRipFile &other) const __asm__("FUN_08f741e0");
    long long fileId;
    long long folderId;
    CHBString path;
    int type;
};

bool CRipFile::operator==(const CRipFile &other) const
{
    bool equal = true;
    if (this != &other)
        equal = fileId == other.fileId && folderId == other.folderId && path == other.path && type == other.type;
    return equal;
}

struct CRipMetadata {
    bool operator==(const CRipMetadata &other) const __asm__("FUN_08f74344");
    CHBString name;
    CHBString value;
};

bool CRipMetadata::operator==(const CRipMetadata &other) const
{
    bool equal = true;
    if (this != &other)
        equal = name == other.name && value == other.value;
    return equal;
}
