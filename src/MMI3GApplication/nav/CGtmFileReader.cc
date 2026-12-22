/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: fclose=0x0804b98c strncpy=0x0804b1ac */
#include "CNavTrace.h"
#include "CGtmFileReader.h"

extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" int fclose(void *file);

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
