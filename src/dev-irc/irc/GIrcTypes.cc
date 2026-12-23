/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN13CGIrcTextFileC1EPKc=0x08046020 _ZN13CGIrcTextFileD1Ev=0x0804615c _ZN9CHBBufferC1Ei=0x080686c0 _ZN9CHBBufferD1Ev=0x080686d4 _ZN17CGIrcMemoryStream5writeEPKvi=0x08046610 _ZN17CGIrcFileIOStream5writeEPKvi=0x08046d60 _ZN17CGIrcFileIOStream4readEPvi=0x08046cbc _ZN17CGIrcFileIOStreamD1Ev=0x080466d8 _ZN17CGIrcFileIOStreamD0Ev=0x08046740 _ZTV17CGIrcFileIOStream=0x0806f564 _Znaj=0x0806a498 _ZdlPv=0x0806a364 */
#include <alloca.h>
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "GIrcTypes.h"

extern int ircTraceLevel __asm__("d_08074d44");
void ircTrace(const char *fmt, ...) __asm__("FUN_08067750");
void ircError(const char *fmt, ...) __asm__("FUN_080676bc");
extern int writeCacheSize __asm__("d_08074c00");

CGIrcTextFile::CGIrcTextFile(const char *name) : m_begin(0), m_position(0), m_end(0)
{
    int fd;
    do
        fd = open(name, O_RDONLY);
    while (fd == -1 && errno == EINTR);
    if (fd == -1) {
        if (ircTraceLevel > 0)
            ircError("Can't open file '%s'\n", name);
        return;
    }
    struct stat st;
    int result = fstat(fd, &st);
    if (result == -1) {
        if (ircTraceLevel > 0)
            ircError("Can't get file size of file '%s'\n", name);
        close(fd);
        return;
    }
    int size = st.st_size;
    char *data = new char[size];
    if (!data) {
        if (ircTraceLevel > 0)
            ircError("Can't get memory\n");
        close(fd);
        return;
    }
    do
        result = ::read(fd, data, size);
    while (result == -1 && errno == EINTR);
    if (result != size) {
        if (ircTraceLevel > 0)
            ircError("Can't get file contents of file '%s'\n", name);
        delete[] data;
        close(fd);
        return;
    }
    close(fd);
    m_begin = data;
    m_position = data;
    m_end = data + size - 1;
}

int CGIrcTextFile::nextEntry(char *key, char *value)
{
    if (m_position >= m_end)
        return -1;
    sscanf(m_position, "%s = %[^\n]", key, value);
    while (m_position < m_end && *m_position != '\n')
        m_position++;
    if (m_position < m_end)
        m_position++;
    return 0;
}

int CGIrcTextFile::read(void *data, unsigned int size)
{
    if (!m_begin)
        return 0;
    unsigned int n = m_end - m_position + 1;
    if (n > size)
        n = size;
    if (n) {
        memcpy(data, m_position, n);
        m_position += n;
    }
    return n;
}

int CGIrcMemoryStream::write(const void *data, int size)
{
    if (data) {
        unsigned int needed = m_size + size;
        if (m_capacity < needed) {
            unsigned int capacity = m_capacity + 1024 <= needed ? needed : m_capacity + 1024;
            char *p = new char[capacity];
            if (!p)
                return -1;
            if (m_data) {
                memcpy(p, m_data, m_size);
                delete[] m_data;
            }
            m_data = p;
            m_capacity = capacity;
        }
        if (m_data) {
            memcpy(m_data + m_size, data, size);
            m_size += size;
        } else
            size = 0;
    } else
        size = 0;
    return size;
}

CGIrcFileIOStream::~CGIrcFileIOStream()
{
    if (m_reader) {
        delete m_reader;
        m_reader = 0;
    }
    if (m_cache) {
        delete m_cache;
        m_cache = 0;
    }
    m_cached = 0;
}

bool CGIrcFileIOStream::open(const char *name, int mode, int buffered)
{
    int flags = O_RDONLY;
    if (mode == Write) {
        do
            m_fd = creat(name, 0644);
        while (m_fd == -1 && errno == EINTR);
        if (m_fd == -1 && (errno == ENOENT || errno == ENOTDIR) != 0) {
            if (ircTraceLevel > 3)
                ircTrace("path %s does not exist\n", name);
            int length = strlen(name);
            char *position = (char *)alloca(length + 1);
            if (position) {
                if (ircTraceLevel > 3)
                    ircTrace("allocated %d bytes for copy\n", length);
                char *path = position;
                char *end = position + length;
                strcpy(path, name);
                do {
                    strsep(&position, "/");
                    if (!position)
                        break;
                    if (position != end) {
                        if (ircTraceLevel > 3)
                            ircTrace("testing prefix %s\n", path);
                        struct stat st;
                        if (stat(path, &st) == -1) {
                            if (ircTraceLevel > 3)
                                ircTrace("%s doesn't exist try to create\n", path);
                            if (mkdir(path, 0644) == 0 && ircTraceLevel > 3)
                                ircTrace("success!\n");
                        } else if (!S_ISDIR(st.st_mode) && ircTraceLevel > 3)
                            ircTrace("%s exists, but is no directory\n", path);
                        position[-1] = '/';
                    }
                } while (position);
                do
                    m_fd = creat(name, 0644);
                while (m_fd == -1 && errno == EINTR);
            }
        }
        m_cache = new CHBBuffer(writeCacheSize);
        if (!m_cache) {
            if (ircTraceLevel > 0)
                ircError("CGIrcFileIOStream(): Error Could not allocate cache for writing file\n");
        } else if (ircTraceLevel > 7)
            ircTrace("CGIrcFileIOStream(): allocated cache for writing file\n");
    } else {
        if (mode == ReadWrite)
            flags = O_RDWR;
        else if (buffered) {
            m_reader = new CGIrcTextFile(name);
            return m_reader && m_reader->data();
        }
        do
            m_fd = ::open(name, flags, 0644);
        while (m_fd == -1 && errno == EINTR);
    }
    return m_fd != -1;
}

int closeFile(int fd) __asm__("FUN_08046a40");
int closeFile(int fd)
{
    int status;
    do
        status = close(fd);
    while (status == -1 && errno == EINTR);
    return status;
}

int CGIrcFileIOStream::exists(const char *name)
{
    struct stat st;
    int found = 0;
    if (stat(name, &st) == 0)
        found = 1;
    if (ircTraceLevel > 3)
        ircTrace("CGIrcFileIOStream::exists(%s) returns %s\n", name, found ? "true" : "false");
    return found;
}

void CGIrcFileIOStream::remove(const char *name)
{
    if (exists(name)) {
        int status = unlink(name);
        int error = errno;
        if (status == 0) {
            if (ircTraceLevel > 3)
                ircTrace("Removed logfile %s\n", name);
        } else if (status == -1) {
            if (ircTraceLevel > 0)
                ircTrace("Could not remove logfile %s - errorCode: %d\n", name, error);
        }
    }
}

void flushCache(int fd, const CHBBuffer &cache, unsigned int size) __asm__("FUN_08046b68");
void flushCache(int fd, const CHBBuffer &cache, unsigned int size)
{
    const char *data = cache.data();
    unsigned int written = 0;
    unsigned int errors = 0;
    if (ircTraceLevel > 7)
        ircTrace("close: write %d bytes from cache to file %d\n", size, fd);
    int error;
    do {
        error = 0;
        int n = write(fd, data + written, size - written);
        if (n > 0)
            written += n;
        else if (n < 0) {
            errors++;
            error = errno;
        }
        if ((written < size && errors < 10) == 0)
            break;
    } while (error == EINTR);
    if (written < size && ircTraceLevel > 0)
        ircError("CGIrcFileIOStream(): Error flushing cache to file: %d of %d bytes written\n", written, size);
}

void CGIrcFileIOStream::close()
{
    if (m_cache) {
        flushCache(m_fd, *m_cache, m_cached);
        delete m_cache;
        m_cache = 0;
    }
    m_cached = 0;
    if (m_fd != -1) {
        closeFile(m_fd);
        m_fd = -1;
    }
    if (m_reader) {
        delete m_reader;
        m_reader = 0;
    }
}

int CGIrcFileIOStream::read(void *data, int size)
{
    if (data) {
        if (m_reader)
            return m_reader->read(data, size);
        int done = 0;
        int n;
        int error;
        do {
            error = 0;
            n = ::read(m_fd, (char *)data + done, size);
            if (n < 0)
                error = errno;
            else {
                done += n;
                size -= n;
            }
        } while ((done < size && n != 0) != 0 && (error == EINTR || error == 0) != 0);
        return done;
    }
    return 0;
}

int CGIrcFileIOStream::write(const void *data, int size)
{
    unsigned int errors = 0;
    int n;
    if (m_cache) {
        int cached = m_cache->write(data, size, m_cached);
        m_cached += cached;
        return cached;
    }
    if (ircTraceLevel > 7)
        ircTrace("writeBuffer: write to file %d\n", m_fd);
    int error;
    do {
        error = 0;
        n = ::write(m_fd, data, size);
        if (n < 0) {
            errors++;
            error = errno;
        }
    } while ((errors < 10 && error == EINTR) != 0);
    if (n < size && ircTraceLevel > 0)
        ircError("CGIrcFileIOStream(): Error writing to file: %d of %d bytes written\n", n, size);
    return n;
}

int CGIrcOutputStream::writeBuffer(const CHBBuffer &buffer, unsigned int size)
{
    char *data = new char[size];
    if (!data) {
        if (ircTraceLevel > 0)
            ircTrace("GIrcTypes.cpp: writeMOST(CHBBuffer): Not enough memory\n");
        return 0;
    }
    buffer.read(data, size, 0);
    int written = write(data, size);
    delete data;
    return written;
}

int CGIrcInputStream::readBuffer(CHBBuffer &buffer, unsigned int size)
{
    char *data = new char[size];
    if (!data) {
        if (ircTraceLevel > 0)
            ircTrace("GIrcTypes.cpp: readMOST(CHBBuffer): Not enough memory\n");
        return 0;
    }
    unsigned int received = read(data, size);
    buffer.write(data, received < size ? received : size, 0);
    delete data;
    return received;
}
