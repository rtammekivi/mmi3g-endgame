/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

struct CDSIThreadErrors {
    int current() __asm__("FUN_086fb6d4");
    void raise(int error) __asm__("FUN_086fb7b4");
};

extern CDSIThreadErrors s_threadErrors __asm__("d_09cf5e04");
extern const CHBTraceInfo s_readTrace __asm__("d_09cf6104");
extern const char s_zeroLength[] __asm__("s_095d5a14");

class CDSIReader {
public:
    unsigned long long readLong() __asm__("FUN_086ffaec");
    short readShort() __asm__("FUN_086ffc0c");
    CHBString readString() __asm__("FUN_086fffa8");
    void ensure(int size) __asm__("FUN_086fff0c");
    int m_0[2];
    int m_size;
    int m_position;
    unsigned char *m_data;
};

unsigned long long CDSIReader::readLong()
{
    int next = m_position + 8;
    if (next > m_size) {
        s_threadErrors.raise(6);
        return 0;
    }
    unsigned long long value = (unsigned long long)m_data[m_position] << 56
        | (unsigned long long)m_data[m_position + 1] << 48
        | (unsigned long long)m_data[m_position + 2] << 40
        | (unsigned long long)m_data[m_position + 3] << 32
        | (unsigned long long)m_data[m_position + 4] << 24
        | (unsigned long long)m_data[m_position + 5] << 16
        | (unsigned long long)m_data[m_position + 6] << 8
        | (unsigned long long)m_data[m_position + 7];
    m_position = next;
    return value;
}


CHBString CDSIReader::readString()
{
    CHBTrace trace(&s_readTrace);
    unsigned short length = readShort();
    if (s_threadErrors.current() != -1)
        return CHBString();
    if (m_position + length > m_size) {
        s_threadErrors.raise(6);
        return CHBString();
    }
    if (length == 0) {
        trace.info(s_zeroLength);
        return CHBString();
    }
    ensure(1);
    if (s_threadErrors.current() != -1)
        return CHBString();
    unsigned char last = m_data[m_position + length];
    m_data[m_position + length] = 0;
    CHBString text((const char *)m_data + m_position);
    m_data[m_position + length] = last;
    m_position += length;
    return text;
}
