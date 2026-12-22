/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CPersistencyInterfaceId sInterfaceId __asm__("d_09cdf5d0");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sFile[] __asm__("s_0954bd50");
extern const char sOpenForReading[] __asm__("s_0954c6c8");
extern const char sOpeningFile[] __asm__("s_0954c6f8");
extern const char sUnknownThread[] __asm__("s_0954c71c");
extern const char sReadOpenFailed[] __asm__("s_0954c75c");
extern const char sWrongAmount[] __asm__("s_0954c790");
extern const char sHeaderFailed[] __asm__("s_0954c7b0");
extern const char sTooSmall[] __asm__("s_0954c7d8");
extern const char sReadHandle[] __asm__("s_0954c7f8");
extern const char sOpenForWriting[] __asm__("s_0954c828");
extern const char sWriteOpenFailed[] __asm__("s_0954c84c");
extern const char sFileTooSmall[] __asm__("s_0954c870");
extern const char sWriteHandle[] __asm__("s_0954c898");

enum {
    ENOENT = 2,
    READ_ONLY = 0,
    READ_WRITE = 2,
    CREATE = 0x102,
    MINIMUM_SIZE = 29
};

struct SFileInfo {
    int m_0[2];
    int m_size;
    int m_12[15];
};

int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int stat(const char *path, SFileInfo *info) __asm__("FUN_0804c55c");
int hbErrno() __asm__("FUN_08080a04");
const char *strerror(int error) __asm__("FUN_080491bc");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int readContent(int &fd, CPersistencyFileBuffer &buffer, int size) __asm__("FUN_08519bf4");

int CPersistencyFileIO::openForReading(const CHBString &path, const CHBString &name, int thread, int skipSmall)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sOpenForReading, name.c_str(), path.c_str());
    int fd = -1;
    CHBString file(path);
    trace.info(sOpeningFile, file.c_str());
    file.append(sSlash);
    file.append(name);
    fd = open(file.c_str(), READ_ONLY, 0400);
    int error = hbErrno();
    CPersistencyFileBuffer *buffer;
    if (thread == 0) {
        buffer = &m_readBuffer;
    } else if (thread == 1) {
        buffer = &m_buffer;
    } else {
        trace.error(sUnknownThread, thread, file.c_str());
        hbSyslog(0, 2, sUnknownThread, thread, file.c_str());
        buffer = &m_readBuffer;
    }
    if (fd == -1) {
        CHBString text;
        text.format(sReadOpenFailed, name.c_str(), strerror(error));
        hbSyslog(0, 2, text.c_str());
        buffer->m_size = 0;
    } else {
        SFileInfo info;
        if (stat(file.c_str(), &info) > -1) {
            int readable = info.m_size > MINIMUM_SIZE || !skipSmall;
            if (readable) {
                int size = readContent(fd, *buffer, info.m_size);
                if (size > 0) {
                    if (info.m_size != size)
                        hbAssertMessage(939, sFile, sWrongAmount);
                    buffer->m_size = size;
                    if (!checkHeader(*buffer, name)) {
                        trace.error(sHeaderFailed, file.c_str());
                        closeAndRemove(fd, path, name);
                        fd = -1;
                    }
                } else {
                    closeAndRemove(fd, path, name);
                    fd = -1;
                }
            } else {
                if (info.m_size != 0)
                    hbAssertMessage(956, sFile, sTooSmall);
                buffer->m_size = 0;
            }
        }
    }
    trace.info(sReadHandle, fd, file.c_str());
    return fd;
}

int CPersistencyFileIO::openForWriting(const CHBString &path, const CHBString &name, int thread, int skipSmall)
{
    int created = 0;
    CHBTrace trace(&tiFileIO);
    trace.info(sOpenForWriting, name.c_str());
    int fd = -1;
    CHBString file(path);
    file.append(sSlash);
    file.append(name);
    fd = open(file.c_str(), READ_WRITE, 0600);
    if (fd == -1 && hbErrno() == ENOENT) {
        created = 1;
        fd = open(file.c_str(), CREATE, 0600);
    }
    CPersistencyFileBuffer *buffer;
    if (thread == 0) {
        buffer = &m_readBuffer;
    } else if (thread == 1) {
        buffer = &m_buffer;
    } else {
        trace.error(sUnknownThread, thread, file.c_str());
        hbSyslog(0, 2, sUnknownThread, thread, file.c_str());
        buffer = &m_buffer;
    }
    if (fd == -1) {
        CHBString text;
        text.format(sWriteOpenFailed, name.c_str());
        hbSyslog(0, 5, text.c_str());
        buffer->m_size = 0;
    } else if (created) {
        m_interfaceId = sInterfaceId;
        buffer->m_size = 0;
    } else {
        SFileInfo info;
        if (stat(file.c_str(), &info) > -1) {
            int readable = info.m_size > MINIMUM_SIZE || !skipSmall;
            if (readable) {
                int size = readContent(fd, *buffer, info.m_size);
                if (size > 0) {
                    if (info.m_size != size)
                        hbAssertMessage(852, sFile, sWrongAmount);
                    buffer->m_size = size;
                    if (!checkHeader(*buffer, name)) {
                        trace.error(sHeaderFailed, file.c_str());
                        closeAndRemove(fd, path, name);
                        fd = -1;
                    }
                } else {
                    closeAndRemove(fd, path, name);
                    fd = -1;
                }
            } else {
                if (info.m_size != 0)
                    hbAssertMessage(869, sFile, sTooSmall);
                hbSyslog(0, 1, sFileTooSmall, file.c_str());
                buffer->m_size = 0;
            }
        }
    }
    trace.info(sWriteHandle, fd);
    return fd;
}
