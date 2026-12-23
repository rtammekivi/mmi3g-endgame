/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN10CISMOIPSpyC1EiPKc=0x08df604c memset=0x0804b7cc memcpy=0x08049910 open=0x0804cc5c write=0x0804a72c close=0x0804d12c */
#include "CISMOIPSpy.h"
#include "CHBString.h"
#include "CHBTrace.h"

extern "C" {
void *memset(void *to, int value, size_t size);
void *memcpy(void *to, const void *from, size_t size);
int open(const char *path, int flags, ...);
int write(int file, const void *data, size_t size);
int close(int file);
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
unsigned hbMilliseconds() __asm__("FUN_080807ac");

extern const CHBTraceInfo traceCreate __asm__("d_09d10388");
extern const CHBTraceInfo traceFlush __asm__("d_09d1037c");
extern const CHBTraceInfo traceLog __asm__("d_09d10370");
extern const char s_defaultName[] __asm__("s_0985bec4");
extern const char s_inSuffix[] __asm__("s_0985becc");
extern const char s_outSuffix[] __asm__("s_0985bed4");
extern const char s_openFailed[] __asm__("s_0985bee0");
extern const char s_file[] __asm__("s_0985bef4");

enum { OPEN_WRITE_CREATE_TRUNCATE = 0x301, FILE_MODE = 0644 };

CISMOIPSpy::CISMOIPSpy(int direction, const char *name) : m_file(-1), m_used(0)
{
    CHBTrace trace(&traceCreate);
    memset(m_buffer, 0, sizeof(m_buffer));
    CHBString path;
    path = name ? name : s_defaultName;
    path.append(direction ? s_inSuffix : s_outSuffix);
    const char *fileName = path.c_str();
    m_file = open(fileName, OPEN_WRITE_CREATE_TRUNCATE, FILE_MODE);
    if (m_file == -1)
        trace.info(s_openFailed, fileName);
}

int CISMOIPSpy::flush()
{
    CHBTrace trace(&traceFlush);
    if (m_file < 0)
        hbAssertFailed(104, s_file);
    const unsigned char *data = m_buffer;
    while (m_used != 0) {
        int written = write(m_file, data, m_used);
        if (m_used == written) {
            m_used = 0;
            return 1;
        }
        if (written <= 0) {
            m_used = 0;
            close(m_file);
            m_file = -1;
            return 0;
        }
        m_used -= written;
        data += written;
    }
    return 1;
}

void CISMOIPSpy::log(unsigned short headerSize, const void *header, unsigned short dataSize, const void *data)
{
    CHBTrace trace(&traceLog);
    if (m_file < 0)
        return;
    if (headerSize == 0 && dataSize == 0)
        return;
    if (headerSize == 0) {
        headerSize = dataSize;
        header = data;
        dataSize = 0;
    }
    unsigned size = headerSize + dataSize + sizeof(unsigned);
    if (size >= BUFFER_SIZE)
        hbAssertFailed(160, s_file);
    if (!header)
        hbAssertFailed(161, s_file);
    if (size >= BUFFER_SIZE)
        return;
    unsigned time = hbMilliseconds();
    if ((unsigned short)size > BUFFER_SIZE - m_used)
        flush();
    unsigned char *position = m_buffer + m_used + sizeof(time);
    unsigned char *digit = position - 1;
    for (unsigned char i = 0; i < sizeof(time); i++) {
        *digit-- = time;
        time >>= 8;
    }
    memcpy(position, header, headerSize);
    position += headerSize;
    m_used += headerSize + sizeof(time);
    if (dataSize != 0) {
        int isValid = position && data;
        if (isValid) {
            memcpy(position, data, dataSize);
            m_used += dataSize;
        }
    }
}
