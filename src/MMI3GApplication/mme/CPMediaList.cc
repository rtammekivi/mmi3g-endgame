/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

struct stat {
    char m_0[72];
};

extern "C" {
int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int fstat(int fd, struct stat *st) __asm__("FUN_0804a7d4");
int close(int fd) __asm__("FUN_0804d12c");
}

enum { SLOTTYPE_HDD = 3 };
enum { MEDIATYPE_1 = 1, MEDIATYPE_2 = 2 };

struct CPMedia {
    long long m_msid;
    long long m_fid;
    int m_type;
    CHBString m_name;
    CHBString m_path;
    int m_28;
    int m_32;
    int m_slottype;
    int m_storage;
    int m_mediatype;
    int m_controller;
    int m_52;
};

class CPMediaList;

extern const int syncOptionFiles __asm__("d_0993395c");
extern const int syncOptionPlaylists __asm__("d_09933954");
extern const int syncOptionHdd __asm__("d_09933950");
extern const int syncOptionExtended __asm__("d_09933958");
extern const CHBTraceInfo traceCheckIpod __asm__("d_09cf7888");
extern const char pathITunesDB[] __asm__("s_095e5f78");
extern const char msgCheckingITunesDB[] __asm__("s_095e5f98");
extern const char msgIpodDBExists[] __asm__("s_095e5fc4");

int mediaSyncOptions(const CPMedia *media, int partial) __asm__("FUN_0876d6d4");
int mediaHasITunesDB(CPMediaList *list, const CHBString &path) __asm__("FUN_0876dc88");

int mediaSyncOptions(const CPMedia *media, int partial)
{
    int options = syncOptionFiles;
    switch (media->m_storage) {
    case 1:
        options = syncOptionFiles;
        break;
    case 2:
        options = syncOptionFiles | syncOptionPlaylists;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        options = syncOptionFiles;
        break;
    case 12:
        options = syncOptionFiles | syncOptionPlaylists;
        break;
    default:
        return 0;
    }
    if (media->m_slottype == SLOTTYPE_HDD)
        options = syncOptionHdd;
    if (media->m_mediatype == MEDIATYPE_1)
        return 0;
    if (media->m_mediatype == MEDIATYPE_2) {
        if (partial)
            return 0;
        if (media->m_storage == 1)
            options = syncOptionFiles | syncOptionExtended;
        else
            options = syncOptionFiles;
    }
    return options;
}

int mediaHasITunesDB(CPMediaList *list, const CHBString &path)
{
    CHBTrace trace(&traceCheckIpod);
    CHBString file = path + CHBString(pathITunesDB);
    int found = 0;
    trace.info(msgCheckingITunesDB, file.c_str());
    int fd = open(file.c_str(), 0);
    if (fd != -1) {
        trace.info(msgIpodDBExists);
        struct stat st;
        if (fstat(fd, &st) != -1)
            found = 1;
        close(fd);
    }
    return found;
}
