/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: fclose=0x0804b98c fopen=0x0804b778 fread=0x0804b5d4 memcpy=0x08049910 memset=0x0804b7cc strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" int fclose(void *file);
bool atEnd(void *file) __asm__("FUN_08049be8");
extern "C" unsigned int fread(void *data, unsigned int size, unsigned int count, void *file);
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
extern "C" void *memset(void *data, int value, unsigned int size);
extern "C" unsigned int strlen(const char *text);

extern "C" void *fopen(const char *path, const char *mode);

extern const char s_readBinary[] __asm__("s_09425454");
extern const char s_openError[] __asm__("s_09425458");
extern const char s_openWarning[] __asm__("s_09425484");
extern const char s_nameNotSet[] __asm__("s_0942551c");
extern const char s_noFileName[] __asm__("s_094254bc");
extern const CNavTraceChannel fileErrorTrace __asm__("d_09bde0c4");
extern const char s_openFiles[] __asm__("s_094254e4");
extern int openFileCount __asm__("d_09a32a70");
extern int openFileLimit __asm__("d_09a32a6c");

CGtmFileReader &CGtmFileReader::operator=(const CGtmFileReader &other)
{
    if (this != &other) {
        m_file = 0;
        m_offset = 0;
        strncpy(m_path, other.m_path, sizeof(m_path));
        m_size = other.m_size;
    }
    return *this;
}

bool CGtmFileReader::close()
{
    bool closed = false;
    if (m_file) {
        openFileCount++;
        fclose(m_file);
        closed = true;
        if (openFileLimit != openFileCount)
            navTrace(gtmFileTrace, s_openFiles, openFileLimit - openFileCount, m_path);
    }
    m_file = 0;
    m_offset = 0;
    return closed;
}

bool CGtmFileReader::open()
{
    bool isOpened = false;
    m_offset = 0;
    m_start = 0;
    m_end = 0;
    const char *path = m_path;
    if (*path) {
        m_file = fopen(m_path, s_readBinary);
        isOpened = m_file != 0;
        if (isOpened)
            openFileLimit++;
        else if (!m_size)
            navTrace(fileErrorTrace, s_openError, m_path);
        if ((unsigned int)(openFileLimit - openFileCount) > 1)
            navTrace(gtmFileTrace, s_openWarning, openFileLimit - openFileCount, m_path);
    } else {
        navTrace(gtmFileTrace, s_noFileName);
    }
    return isOpened;
}

const void *CGtmFileReader::read(unsigned int offset, unsigned int size)
{
    char *data = 0;
    if (m_buffer && m_position && m_file && size <= m_bufferSize) {
        if (offset < m_start) {
            close();
            open();
            if (m_file) {
                m_start = 0;
                m_end = fread(m_buffer, 1, m_wanted + m_kept, m_file);
            }
        }
        if (offset + size >= m_end && !atEnd(m_file)) {
            do {
                m_kept = m_end > offset ? m_end - offset : 0;
                m_position = m_buffer + m_kept;
                m_wanted = m_bufferSize - m_kept;
                m_start = m_end - m_kept;
                if (m_kept)
                    memcpy(m_buffer, m_buffer + m_bufferSize - m_kept, m_kept);
                m_end += fread(m_position, 1, m_wanted, m_file);
            } while (offset + size > m_end && !atEnd(m_file));
        }
        if (offset >= m_start && size + offset <= m_end)
            data = m_buffer + offset - m_start;
    }
    return data;
}

void CGtmFileReader::setPath(const char *name, const char *path, const char *directory)
{
    if (isOpen())
        close();
    memset(m_path, 0, sizeof(m_path));
    if (name) {
        char *to = m_path;
        int size = sizeof(m_path);
        if (path && strncpy(to, path, size)) {
            int length = strlen(path);
            to += length;
            size -= length;
            if (to[-1] != '/') {
                *to++ = '/';
                size--;
            }
        }
        if (directory && strncpy(to, directory, size)) {
            directory += *directory == '/';
            if (strncpy(to, directory, size)) {
                int length = strlen(directory);
                to += length;
                size -= length;
                if (to[-1] != '/') {
                    *to++ = '/';
                    size--;
                }
            }
        }
        strncpy(to, name, size);
    } else if (!m_size) {
        navTrace(gtmFileTrace, s_nameNotSet);
    }
}
