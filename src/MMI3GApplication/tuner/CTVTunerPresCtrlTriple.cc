/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8TVTripleC1Ehhh=0x089b5c6c _ZN7TVBytesC1Ehh=0x089b5c58 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceBytes __asm__("d_09d08724");
extern const CHBTraceInfo traceBcd __asm__("d_09d086f4");

struct TVTriple {
    unsigned char m_a;
    unsigned char m_b;
    unsigned char m_c;
    TVTriple(unsigned char a, unsigned char b, unsigned char c);
};

struct TVBytes {
    unsigned char m_a;
    unsigned char m_b;
    TVBytes(unsigned char a, unsigned char b);
};

class CTVTunerPresCtrl {
public:
    TVBytes bytes(const unsigned char *p) __asm__("FUN_089b611c");
    TVTriple bcd(const unsigned char *p) __asm__("FUN_089b622c");
};

static inline unsigned char bcdByte(unsigned char b)
{
    return (b >> 4) * 10 + (b & 15);
}

TVTriple::TVTriple(unsigned char a, unsigned char b, unsigned char c)
{
    m_a = a;
    m_b = b;
    m_c = c;
}

TVBytes CTVTunerPresCtrl::bytes(const unsigned char *p)
{
    CHBTrace trace(&traceBytes);
    return TVBytes(p[0], p[1]);
}

TVTriple CTVTunerPresCtrl::bcd(const unsigned char *p)
{
    CHBTrace trace(&traceBcd);
    return TVTriple(bcdByte(p[0]), bcdByte(p[1]), bcdByte(p[2]));
}
