/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: fclose=0x0804b98c fopen=0x0804b778 strncpy=0x0804b1ac */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" int fclose(void *file);

extern "C" void *fopen(const char *path, const char *mode);

extern const char s_readBinary[] __asm__("s_09425454");
extern const char s_openError[] __asm__("s_09425458");
extern const char s_openWarning[] __asm__("s_09425484");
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
    m_values[5] = 0;
    m_values[6] = 0;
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
