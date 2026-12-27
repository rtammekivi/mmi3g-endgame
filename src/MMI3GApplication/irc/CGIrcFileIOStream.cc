/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fcheck-new -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN12CHBErrorDataC1Ei=0x08c7aa24 _ZN12CHBErrorDataD1Ev=0x08c7aa60 _ZN17CGIrcFileContentsD1Ev=0x09028f34 __udivdi3_i4=0x0804c428 memcpy=0x08049910 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN17CGIrcFileContentsC1EPKc=0x09028df8 strlen=0x0804cc08 __stackavail=0x0804a080 strcpy=0x08048cd0 strsep=0x0804c134 */
#include "CGIrcFileIOStream.h"

typedef __builtin_va_list va_list;

struct FileStatus {
    int m_0[11];
    unsigned m_mode;
    int m_48[6];
};

extern "C" {
void *memset(void *dst, int c, unsigned n) __asm__("FUN_0804b7cc");
int close(int fd) __asm__("FUN_0804d12c");
int read(int fd, void *data, unsigned size) __asm__("FUN_0804af98");
int write(int fd, const void *data, unsigned size) __asm__("FUN_0804a72c");
int creat(const char *path, int mode) __asm__("FUN_08049a28");
int open(const char *path, int mode, ...) __asm__("FUN_0804cc5c");
int stat(const char *path, FileStatus *status) __asm__("FUN_0804c55c");
int mkdir(const char *path, int mode) __asm__("FUN_0804d110");
unsigned strlen(const char *text);
unsigned __stackavail();
char *strcpy(char *to, const char *from);
char *strsep(char **text, const char *delimiters);
int *__get_errno_ptr(void) __asm__("FUN_0804acc0");

int ClockTime(int id, const unsigned long long *next, unsigned long long *old) __asm__("FUN_0804aa74");
int fprintf(void *f, const char *format, ...) __asm__("FUN_0804a7f0");
int vfprintf(void *f, const char *format, va_list ap) __asm__("FUN_0804d1d4");
int printf(const char *format, ...) __asm__("FUN_08048fc4");
int vprintf(const char *format, va_list ap) __asm__("FUN_0804a978");
}

extern char standardError[] __asm__("d_09a61720");
extern const char *programName __asm__("d_09a611e0");

extern const char s_noPath[] __asm__("s_0997c244");
extern const char s_copy[] __asm__("s_0997c25c");
extern const char s_separator[] __asm__("s_0997c27c");
extern const char s_prefix[] __asm__("s_0997c280");
extern const char s_create[] __asm__("s_0997c294");
extern const char s_success[] __asm__("s_0997c2b4");
extern const char s_noDirectory[] __asm__("s_0997c2c0");
extern const char s_noCache[] __asm__("s_0997c2e0");
extern const char s_cache[] __asm__("s_0997c328");
extern const char s_writingCache[] __asm__("s_0997c3e0");
extern const char s_flushFailed[] __asm__("s_0997c410");
extern const char s_writeFile[] __asm__("s_0997c45c");
extern const char s_writeFailed[] __asm__("s_0997c47c");
extern const char s_program[] __asm__("s_0997c4f0");
extern const char s_ticks[] __asm__("s_0997c514");
extern const char s_ticksFailed[] __asm__("s_0997c550");

#define errno (*__get_errno_ptr())

enum { O_RDWR = 2, FileMode = 0644 };
enum { ENOENT = 2, EINTR = 4, ENOTDIR = 20 };
enum { S_IFMT = 0xf000, S_IFDIR = 0x4000 };

#define alloca(size) ((((size) + 3) & ~3) < __stackavail() ? __builtin_alloca(size) : 0)

unsigned ircTicks() __asm__("FUN_09029a2c");
void ircFlushCache(int fd, const CHBErrorData &cache, unsigned size) __asm__("FUN_0902936c");
int ircClose(int fd) __asm__("FUN_09029330");

void ircError(const char *format, ...)
{
    va_list ap;
    __builtin_stdarg_start(ap, format);
    fprintf(standardError, s_program, programName);
    vfprintf(standardError, format, ap);
}

void ircTrace(const char *format, ...)
{
    va_list ap;
    __builtin_stdarg_start(ap, format);
    printf(s_program, programName);
    vprintf(format, ap);
}

unsigned ircTicks()
{
    unsigned long long now;

    unsigned result;

    if (ClockTime(2, 0, &now) != -1) {
        unsigned long long ticks = now / 10000000;
        result = ticks & 0xffffff;
        if (ircTraceLevel > 8)
            ircTrace(s_ticks, now, ticks);
    } else {
        if (ircTraceLevel > 0)
            ircError(s_ticksFailed);
        result = 0;
    }
    return result;
}

void ircFlushCache(int fd, const CHBErrorData &cache, unsigned size)
{
    unsigned written = 0;
    unsigned attempts = 0;
    int error;
    int again;
    const char *data = cache.m_rep->m_data;

    if (ircTraceLevel > 7)
        ircTrace(s_writingCache, size, fd);
    do {
        error = 0;
        int count = write(fd, data + written, size - written);
        if (count > 0) {
            written += count;
        } else if (count < 0) {
            attempts++;
            error = errno;
        }
        again = written < size && attempts < 10;
        if (again)
            again = error == EINTR;
    } while (again);
    if (written < size && ircTraceLevel > 0)
        ircError(s_flushFailed, written, size);
}

void CGIrcFileIOStream::close()
{
    if (m_cache) {
        ircFlushCache(m_fd, *m_cache, m_cacheSize);
        delete m_cache;
        m_cache = 0;
    }
    m_cacheSize = 0;
    if (m_fd != -1) {
        ircClose(m_fd);
        m_fd = -1;
    }
    if (m_contents) {
        delete m_contents;
        m_contents = 0;
    }
}

int CGIrcFileIOStream::open(const char *path, int mode, bool cached)
{
    int flags = 0;
    if (mode == IRC_OPEN_WRITE) {
        int isMissing = 0;
        for (;;) {
            m_fd = creat(path, FileMode);
            if (m_fd != -1)
                break;
            if (errno != EINTR) {
                isMissing = 1;
                break;
            }
        }
        if (isMissing) {
            int error = errno;
            isMissing = (error == ENOENT) | (error == ENOTDIR);
        }
        if (isMissing) {
            if (ircTraceLevel > 3)
                ircTrace(s_noPath, path);
            int length = strlen(path);
            char *next = (char *)alloca(length + 1);
            if (next) {
                if (ircTraceLevel > 3)
                    ircTrace(s_copy, length);
                char *copy = next;
                char *end = copy + length;
                strcpy(copy, path);
                do {
                    strsep(&next, s_separator);
                    if (!next)
                        break;
                    if (next != end) {
                        if (ircTraceLevel > 3)
                            ircTrace(s_prefix, copy);
                        FileStatus status;
                        if (stat(copy, &status) == -1) {
                            if (ircTraceLevel > 3)
                                ircTrace(s_create, copy);
                            if (mkdir(copy, FileMode) == 0 && ircTraceLevel > 3)
                                ircTrace(s_success);
                        } else if ((status.m_mode & S_IFMT) != S_IFDIR) {
                            if (ircTraceLevel > 3)
                                ircTrace(s_noDirectory, copy);
                        }
                        next[-1] = '/';
                    }
                } while (next);
                do {
                    m_fd = creat(path, FileMode);
                } while (m_fd == -1 && errno == EINTR);
            }
        }
        m_cache = new CHBErrorData(ircCacheSize);
        if (!m_cache) {
            if (ircTraceLevel > 0)
                ircError(s_noCache);
        } else {
            if (ircTraceLevel > 7)
                ircTrace(s_cache);
        }
    } else {
        if (mode == IRC_OPEN_READ_WRITE) {
            flags = O_RDWR;
        } else if (cached) {
            m_contents = new CGIrcFileContents(path);
            return m_contents && m_contents->data();
        }
        do {
            m_fd = ::open(path, flags, FileMode);
        } while (m_fd == -1 && errno == EINTR);
    }
    return m_fd != -1;
}

int CGIrcFileIOStream::read(void *data, int size)
{
    if (data) {
        if (m_contents)
            return m_contents->read(data, size);
        int count;
        int error;
        int again;
        int total = 0;
        do {
            error = 0;
            count = ::read(m_fd, (char *)data + total, size);
            if (count < 0) {
                error = errno;
            } else {
                total += count;
                size -= count;
            }
            again = total < size && count != 0;
            if (again)
                again = error == EINTR || error == 0;
        } while (again);
        return total;
    }
    return 0;
}

int CGIrcFileIOStream::write(const void *data, int size)
{
    unsigned attempts = 0;
    int count;
    int error;
    int again;

    if (m_cache) {
        int count = m_cache->set(data, size, m_cacheSize);
        m_cacheSize += count;
        return count;
    }
    if (ircTraceLevel > 7)
        ircTrace(s_writeFile, m_fd);
    do {
        error = 0;
        count = ::write(m_fd, data, size);
        if (count < 0) {
            attempts++;
            error = errno;
        }
        again = attempts < 10 && error == EINTR;
    } while (again);
    if (count < size && ircTraceLevel > 0)
        ircError(s_writeFailed, count, size);
    return count;
}

int CGIrcDevice::open()
{
    return m_stream.open(m_path.c_str(), IRC_OPEN_READ_WRITE, false);
}

int CGIrcDevice::request(CGIrcMessage &message)
{
    CGIrcLock lock(&m_lock);
    if (message.send(output()))
        return message.receive(input());
    return 0;
}

int CGIrcMessage::receive(IIrcInput *input)
{
    memset(&m_reply, 0, sizeof(m_reply));
    int count = input->read(&m_reply, sizeof(m_reply));
    if (m_reply.version == 6) {
        if (m_reply.length - count + 2 > 1u)
            input->read(&m_error, 2);
        return false;
    }
    m_error = 0;
    return count == 8;
}
