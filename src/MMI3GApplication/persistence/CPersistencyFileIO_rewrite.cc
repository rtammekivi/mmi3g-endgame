/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 strncmp=0x0804b0cc rename=0x0804a534 free=0x0805e7a0 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CHBTraceInfo tiRewrite __asm__("d_09cdf54c");
extern const char *const sTemporaryPrefix __asm__("d_09a379b0");
extern const CHBString sGeneralPrefix __asm__("d_09cdf580");
extern const CHBString sProfilePrefix __asm__("d_09cdf57c");
extern const CHBString sExportPath __asm__("d_09a6b4c0");
extern const char sEmpty[] __asm__("s_0954b7a0");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sExportOpening[] __asm__("s_0954c08c");
extern const char sExportWritten[] __asm__("s_0954c0b8");
extern const char sExportEarly[] __asm__("s_0954c0f0");
extern const char sExportFailed[] __asm__("s_0954c124");
extern const char sNoFreeSpace[] __asm__("s_0954c1d0");
extern const char sFullSuccess[] __asm__("s_0954c214");
extern const char sRenameFailed[] __asm__("s_0954c238");
extern const char sWriteFailed[] __asm__("s_0954c260");
extern const char sRemovedTemporary[] __asm__("s_0954c288");
extern const char sTemporaryNotRemoved[] __asm__("s_0954c2ac");
extern const char sRewriteFailed[] __asm__("s_0954c2d4");
extern const char sNotEnoughStorage[] __asm__("s_0954c314");
extern const char sEmptyStream[] __asm__("s_0954c364");
extern const char sOpenFailed[] __asm__("s_0954c3a0");
extern const char sNoRoom[] __asm__("s_0954c3d4");
extern const char sNoRoomWarning[] __asm__("s_0954c42c");
extern const char sNoDirectory[] __asm__("s_0954c8c8");
extern const char sNoSize[] __asm__("s_0954c8ec");

struct SDirectory;

struct SDirectoryEntry {
    int m_0[4];
    short m_recordLength;
    short m_nameLength;
    char m_name[1];
};

struct SFileInfo {
    int m_0[2];
    int m_size;
    int m_12[15];
};

struct SDirectoryExtra {
    unsigned short m_length;
    unsigned short m_type;
    int m_4;
    SFileInfo m_info;
};

int write(int fd, const void *data, int size) __asm__("FUN_0804a72c");
int close(int fd) __asm__("FUN_0804d12c");
int unlink(const char *path) __asm__("FUN_08049c04");
int stat(const char *path, SFileInfo *info) __asm__("FUN_0804c55c");
int hbErrno() __asm__("FUN_08080a04");
char *tempnam(const char *path, const char *prefix) __asm__("FUN_0804cb98");
char *dirname(char *path) __asm__("FUN_080497dc");
char *basename(char *path) __asm__("FUN_0804a5a4");
extern "C" int rename(const char *from, const char *to);
extern "C" void free(void *);
const char *strerror(int error) __asm__("FUN_080491bc");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

int CPersistencyFileIO::processTransactionExport(const CPersistencyFileIOJob &job)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sExportOpening, job.m_fileName->c_str());
    if (!job.m_fileName)
        return 0;
    if (m_exportHandler) {
        unsigned maximumSize = m_exportHandler->maximumSize();
        unsigned index = 0;
        CHBString roleName(sEmpty);
        int fd = openForWriting(sExportPath, *job.m_fileName, 1, 1);
        if (fd != -1) {
            while (index < m_normalFiles.count()) {
                CHBByteStream data;
                do {
                    CHBString name(m_normalFiles.name(index));
                    ++index;
                    readFile(data, roleName, name, 0);
                } while (data.size() < maximumSize && index < m_normalFiles.count());
                CHBByteStream output;
                m_exportHandler->convert(data, output);
                int size = output.available();
                int written = write(fd, output.data(), size);
                trace.info(sExportWritten, size, written);
                if (size != written) {
                    close(fd);
                    trace.error(sExportFailed);
                    return 0;
                }
            }
            trace.info(sExportEarly);
            index = 0;
            while (index < m_earlyFiles.count()) {
                CHBByteStream data;
                do {
                    CHBString name(m_earlyFiles.name(index));
                    ++index;
                    readFile(data, roleName, name, 1);
                } while (data.size() < maximumSize && index < m_earlyFiles.count());
                CHBByteStream output;
                m_exportHandler->convert(data, output);
                int size = output.available();
                int written = write(fd, output.data(), size);
                trace.info(sExportWritten, size, written);
                if (size != written) {
                    trace.error(sExportFailed);
                    return 0;
                }
            }
            close(fd);
        }
    } else {
        return 0;
    }
    return 1;
}

int CPersistencyFileIO::rewriteFile(const CHBString &path, const CHBString &name, int early,
                                    const CPersistencyDataSetStreams *changes)
{
    CHBTrace trace(&tiFileIO);
    int result = 0;
    int available = 0;
    CPersistencyFileCache *files = &m_earlyFiles;
    CHBString file = path + sSlash + name;
    if (early != 1)
        files = &m_normalFiles;
    int index = files->indexOf(name.c_str());
    if (!getFreeStorage(early, available)) {
        trace.error(sNoFreeSpace);
        return 0;
    }
    int fd = openForReading(path, name, 1, 1);
    if (fd >= 0) {
        CHBByteStream data = getStreamFromFile(changes);
        if (data.available() != 0) {
            close(fd);
            if (data.available() <= (unsigned)available) {
                char *temporary = tempnam(path.c_str(), sTemporaryPrefix);
                CHBString temporaryFile(temporary);
                const char *newName = basename(temporary);
                const char *directory = dirname(temporary);
                fd = openForWriting(directory, newName, 1, 1);
                if (fd >= 0) {
                    result = writeToOpenFile(fd, temporaryFile.c_str(), data);
                    if (result) {
                        if (rename(temporaryFile.c_str(), file.c_str()) == 0) {
                            trace.info(sFullSuccess);
                            files->update(index, data.size(), data.size());
                            result = 1;
                        } else {
                            result = 0;
                            trace.error(sRenameFailed, file.c_str());
                        }
                    } else {
                        trace.error(sWriteFailed, temporaryFile.c_str());
                    }
                    if (!result) {
                        if (unlink(temporaryFile.c_str()) == 0) {
                            if (trace.isEnabled(32))
                                traceNotice(&trace, sRemovedTemporary, temporaryFile.c_str());
                        } else {
                            if (trace.isEnabled(2))
                                trace.critical(sTemporaryNotRemoved, temporaryFile.c_str(), strerror(hbErrno()));
                            hbSyslog(0, 2, sTemporaryNotRemoved, temporaryFile.c_str(), strerror(hbErrno()));
                        }
                    }
                } else {
                    hbSyslog(0, 1, sRewriteFailed, temporaryFile.c_str());
                }
                free(temporary);
            } else {
                trace.error(sNotEnoughStorage, file.c_str(), data.available());
            }
        } else {
            close(fd);
            trace.error(sEmptyStream);
        }
    } else {
        trace.error(sOpenFailed, file.c_str());
    }
    return result;
}

int CPersistencyFileIO::makeRoom(const CHBString &path, int early)
{
    int result = 1;
    CHBTrace trace(&tiRewrite);
    CPersistencyFileCache *files = early ? &m_earlyFiles : &m_normalFiles;
    int threshold;
    if (early)
        threshold = (unsigned)m_earlyLimit * (m_fillPercentage - 1) / 100 * 1024;
    else
        threshold = (unsigned)m_normalLimit * (m_fillPercentage - 1) / 100 * 1024;
    const char *name = files->nextOversized();
    while (threshold < files->usedSize() && name) {
        result = rewriteFile(path, CHBString(name), early, 0);
        name = files->nextOversized();
        if (!result)
            break;
    }
    if (threshold < files->usedSize() && !name) {
        hbSyslog(0, 3, sNoRoom, threshold, files->usedSize());
        result = 0;
        trace.warning(sNoRoomWarning, threshold, files->usedSize());
    }
    return result;
}

static inline SDirectoryExtra *firstExtra(SDirectoryEntry *entry)
{
    return (SDirectoryExtra *)((char *)entry + ((entry->m_nameLength + 28) & ~7));
}

static inline SDirectoryExtra *nextExtra(SDirectoryExtra *extra)
{
    return (SDirectoryExtra *)((unsigned)((char *)extra + extra->m_length + 15) & ~7);
}

#define IS_VALID_EXTRA(extra, entry)                                                                \
    ((unsigned)((char *)(extra) - (char *)(entry)) + 8 <= (unsigned short)(entry)->m_recordLength   \
     && (unsigned)((char *)(extra) - (char *)(entry)) + (extra)->m_length + 8                       \
            <= (unsigned short)(entry)->m_recordLength)

extern "C" int strncmp(const char *a, const char *b, unsigned size);
SDirectory *opendir(const char *path) __asm__("FUN_0804ba88");
SDirectoryEntry *readdir(SDirectory *directory) __asm__("FUN_08049f4c");
int closedir(SDirectory *directory) __asm__("FUN_0804cee0");

void CPersistencyFileIO::scanDirectory(CPersistencyFileCache &files, int early)
{
    CHBTrace trace(&tiFileIO);
    CHBString path(m_normalPath);
    if (early == 1)
        path = m_earlyPath;
    SDirectory *directory = opendir(path.c_str());
    if (!directory) {
        trace.error(sNoDirectory, path.c_str());
    } else {
        for (SDirectoryEntry *entry = readdir(directory); entry; entry = readdir(directory)) {
            if (strncmp(entry->m_name, sGeneralPrefix.c_str(), sGeneralPrefix.length()) == 0
                || strncmp(entry->m_name, sProfilePrefix.c_str(), sProfilePrefix.length()) == 0) {
                int found = 0;
                for (SDirectoryExtra *extra = firstExtra(entry); !found && IS_VALID_EXTRA(extra, entry);
                     extra = nextExtra(extra)) {
                    switch (extra->m_type) {
                    case 1:
                    case 2:
                        files.insert(entry->m_name, extra->m_info.m_size);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    SFileInfo info;
                    if (stat((path + sSlash + entry->m_name).c_str(), &info) == 0) {
                        files.insert(entry->m_name, info.m_size);
                    } else {
                        hbSyslog(0, 2, sNoSize, entry->m_name);
                        files.insert(entry->m_name, 0);
                    }
                }
            }
        }
        closedir(directory);
    }
}
