/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 */
#include "CPersistencyFileIO.h"

void *hbAlloc(unsigned size) __asm__("FUN_0807e3b0");
void hbFree(void *block) __asm__("FUN_0807e3c4");

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const char sJournal[] __asm__("s_0954b84c");
extern const char sJournalFailed[] __asm__("s_0954b874");
extern const char sJournalNotOpen[] __asm__("s_0954b8bc");
extern const char sWriteData[] __asm__("s_0954ba58");
extern const char sWritten[] __asm__("s_0954ba84");
extern const char sIncomplete[] __asm__("s_0954baa4");
extern const char sWriteIncomplete[] __asm__("s_0954bac8");
extern const char sTooManyWritten[] __asm__("s_0954baf8");
extern const char sRetry[] __asm__("s_0954bb2c");
extern const char sAgain[] __asm__("s_0954bb5c");
extern const char sWriteError[] __asm__("s_0954bb64");
extern const char sFinallyFailed[] __asm__("s_0954bb80");
extern const char sWriteFailed[] __asm__("s_0954bb98");
extern const char sFreeSpace[] __asm__("s_0954bbac");
extern const char sNoFileSystemInfo[] __asm__("s_0954bbdc");
extern const char sNoBuffer[] __asm__("s_0954bc98");
extern const char sReadError[] __asm__("s_0954bccc");
extern const char sReadingFrom[] __asm__("s_0954bd14");
extern const char sNumber[] __asm__("s_0954bd2c");
extern const char sReturned[] __asm__("s_0954bd30");
extern const char sErrorWas[] __asm__("s_0954bd3c");
extern const char sQuote[] __asm__("s_0954bd4c");
extern const char sFile[] __asm__("s_0954bd50");
extern const char sRecover[] __asm__("s_0954bd68");
extern const char sSecondOpenFailed[] __asm__("s_0954bd98");
extern const char sSecondWriteOk[] __asm__("s_0954bddc");
extern const char sTruncatedWriteFailed[] __asm__("s_0954be00");

struct SFileSystemInfo {
    unsigned m_blockSize;
    int m_4[3];
    unsigned m_freeBlocks;
    int m_20[37];
};

#define TRACE_ERROR(...)            \
    do {                            \
        trace.error(__VA_ARGS__);   \
    } while (0)

enum {
    EINTR = 4,
    EAGAIN = 11,
    TRUNCATE_WRITE = 0x30a
};

CHBStream &operator<<(CHBStream &stream, const unsigned short &value) __asm__("FUN_0805e9ba");
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");
void hbAssertMessage(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
int hbErrno() __asm__("FUN_08080a04");
int open(const char *path, int flags, ...) __asm__("FUN_0804cc5c");
int read(int fd, void *data, int size) __asm__("FUN_0804af98");
int write(int fd, const void *data, int size) __asm__("FUN_0804a72c");
int close(int fd) __asm__("FUN_0804d12c");
int fstatvfs(int fd, SFileSystemInfo *info) __asm__("FUN_0804ab54");
const char *strerror(int error) __asm__("FUN_080491bc");
int readContent(int &fd, CPersistencyFileBuffer &buffer, int size) __asm__("FUN_08519bf4");

static inline int isInterrupted(int count, int error)
{
    return count < 0 && error == EINTR;
}

static inline int isIncomplete(int count, int size, int error)
{
    return count < size && error == 0;
}

static inline int isDifferent(int count, int size, int error)
{
    return count != size && error == 0;
}

static inline int isPartial(int count, int size)
{
    return count > 0 && size >= count;
}

int CPersistencyFileIO::writeJournal(const CPersistencyFileIOJob &job)
{
    int opened = 0;
    CHBTrace trace(&tiFileIO);
    trace.info(sJournal);
    CHBByteStream stream;
    int fd = openForWriting(m_journalPath, m_journalName, 1, 0);
    if (fd != -1) {
        stream << job.m_journalId;
        if (!writeData(fd, stream.size(), stream.data()))
            trace.error(sJournalFailed);
        opened = 1;
    } else {
        trace.error(sJournalNotOpen);
    }
    return opened;
}

int CPersistencyFileIO::writeData(int fd, int size, const unsigned char *data)
{
    CHBTrace trace(&tiFileIO);
    int error = 0;
    int written = 0;
    trace.info(sWriteData, fd, size, data);
    int result = 0;
    int valid = fd != -1 && data;
    if (valid) {
        do {
            written = write(fd, data, size);
            error = hbErrno();
        } while (isInterrupted(written, error));
        trace.info(sWritten, size, written);
    }
    if (size == written) {
        result = 1;
    } else if (data) {
        trace.warning(sIncomplete);
        hbSyslog(0, 4, sWriteIncomplete);
        do {
            if (isPartial(written, size)) {
                data += written;
                if (written <= size) {
                    size -= written;
                } else {
                    trace.error(sTooManyWritten, size, written);
                }
            }
            switch (error) {
            case 0:
                if (trace.isEnabled(64))
                    trace.debug(sRetry, size);
                written = write(fd, data, size);
                break;
            case EAGAIN:
                trace.info(sAgain);
                written = write(fd, data, size);
                break;
            default:
                trace.error(sWriteError, error, strerror(error));
            }
            error = hbErrno();
        } while (isInterrupted(written, error) || isDifferent(written, size, error) || error == EAGAIN);
        if (error) {
            trace.error(sFinallyFailed);
            hbSyslog(0, 2, sWriteFailed, strerror(error));
            SFileSystemInfo info;
            if (fstatvfs(fd, &info) == 0) {
                if (trace.isEnabled(2))
                    trace.critical(sFreeSpace, (unsigned long long)info.m_freeBlocks * info.m_blockSize);
                hbSyslog(0, 5, sFreeSpace, (unsigned long long)info.m_freeBlocks * info.m_blockSize);
            } else {
                trace.error(sNoFileSystemInfo);
                hbSyslog(0, 5, sNoFileSystemInfo);
            }
        } else {
            result = 1;
        }
    }
    close(fd);
    return result;
}

int readContent(int &fd, CPersistencyFileBuffer &buffer, int size)
{
    int bytesRead = -1;
    CHBTrace trace(&tiFileIO);
    if (buffer.m_size < size) {
        if (buffer.m_data)
            hbFree(buffer.m_data);
        buffer.m_data = (char *)hbAlloc(size);
        if (buffer.m_data) {
            buffer.m_size = size;
        } else {
            if (trace.isEnabled(2))
                trace.critical(sNoBuffer, size);
            buffer.m_size = 0;
        }
    }
    if (buffer.m_data) {
        bytesRead = read(fd, buffer.m_data, size);
        int error = hbErrno();
        while (isIncomplete(bytesRead, size, error) || error == EINTR) {
            bytesRead += read(fd, buffer.m_data + bytesRead, size);
            error = hbErrno();
        }
        if (error != 0 && error != -1) {
            TRACE_ERROR(sReadError, size, bytesRead, strerror(error));
            bytesRead = -1;
            fd = -1;
        }
    }
    return bytesRead;
}

int CPersistencyFileIO::writeToOpenFile(int fd, const char *path, CHBByteStream &data)
{
    CHBTrace trace(&tiFileIO);
    int result = 0;
    char buffer[500];
    int count = read(fd, buffer, sizeof(buffer));
    CHBString message(sReadingFrom);
    if (count == 0) {
        result = writeData(fd, data.size(), data.data());
    } else {
        message += path;
        {
            CHBString number;
            number.format(sNumber, count);
            message += sReturned;
            message += number;
            message += sErrorWas;
            message += strerror(hbErrno());
            message += sQuote;
        }
        hbAssertMessage(2531, sFile, message.c_str());
        hbSyslog(0, 1, message.c_str());
        trace.warning(sRecover);
        if (fd > 0)
            close(fd);
        fd = open(path, TRUNCATE_WRITE, 0600);
        if (fd == -1) {
            CHBString text;
            text.format(sSecondOpenFailed, path);
            hbSyslog(0, 1, text.c_str());
            trace.error(sSecondOpenFailed, path);
        } else {
            result = writeData(fd, data.size(), data.data());
            if (result == 1)
                trace.info(sSecondWriteOk);
            else
                trace.error(sTruncatedWriteFailed, path);
        }
    }
    return result;
}
