/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9F08367ddcC1Ev=0x08392d08 _ZN9F08367ddcD1Ev=0x08392d74 */
#include "../hb/CHBTrace.h"

extern const CHBTraceInfo traceB __asm__("d_09cd9180");
extern const char f08367ddcFmt[] __asm__("s_09495e98");
extern const char f08367ddc0[] __asm__("s_09495ed4");
extern const char f08367ddc1[] __asm__("s_09495ee4");
extern const char f08367ddc2[] __asm__("s_09495ef0");
extern const char f08367ddc3[] __asm__("s_09495efc");
extern const char f08367ddc4[] __asm__("s_09495f10");
extern const char f08367ddc5[] __asm__("s_09495f24");
extern const char f08367ddc6[] __asm__("s_09495f30");
extern const char f08367ddc7[] __asm__("s_09495f40");
extern const char f08367ddc8[] __asm__("s_09495f50");
extern const char f08367ddc9[] __asm__("s_09495f68");
extern const char f08367ddc10[] __asm__("s_09495f80");
extern const char f08367ddc11[] __asm__("s_09495f98");

struct F08367ddc {
    F08367ddc();
    ~F08367ddc();
    int m_0, m_4, m_8, m_12, m_16, m_20, m_24, m_28, m_32, m_36, m_40, m_44;
};
class C08367ddc {
public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v32();
    virtual void v36();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v52();
    virtual void v56();
    virtual void v60();
    virtual void setFlags(const F08367ddc &f);
    void decode(unsigned bits) __asm__("FUN_08367ddc");
};

void C08367ddc::decode(unsigned bits)
{
    CHBTrace trace(&traceB);
    F08367ddc f;
    f.m_0 = bits & 1;
    f.m_4 = (bits >> 1) & 1;
    f.m_8 = (bits >> 2) & 1;
    f.m_12 = (bits >> 3) & 1;
    f.m_16 = (bits >> 4) & 1;
    f.m_20 = (bits >> 5) & 1;
    f.m_24 = (bits >> 6) & 1;
    f.m_28 = (bits >> 7) & 1;
    f.m_32 = (bits >> 8) & 1;
    f.m_36 = (bits >> 9) & 1;
    f.m_40 = (bits >> 10) & 1;
    f.m_44 = (bits >> 11) & 1;
    trace.info(f08367ddcFmt, bits);
    if (f.m_0)
        trace.info(f08367ddc0);
    if (f.m_4)
        trace.info(f08367ddc1);
    if (f.m_8)
        trace.info(f08367ddc2);
    if (f.m_12)
        trace.info(f08367ddc3);
    if (f.m_16)
        trace.info(f08367ddc4);
    if (f.m_20)
        trace.info(f08367ddc5);
    if (f.m_24)
        trace.info(f08367ddc6);
    if (f.m_28)
        trace.info(f08367ddc7);
    if (f.m_32)
        trace.info(f08367ddc8);
    if (f.m_36)
        trace.info(f08367ddc9);
    if (f.m_40)
        trace.info(f08367ddc10);
    if (f.m_44)
        trace.info(f08367ddc11);
    setFlags(f);
}
