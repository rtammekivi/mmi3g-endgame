/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

struct NameSrcO {
    const char *get() __asm__("FUN_0881f348");
};

struct SinkO {
    void run() __asm__("FUN_0881c2a0");
    void run2() __asm__("FUN_0881bcb0");
    void run3() __asm__("FUN_0881c3c8");
    char m_[4];
};

struct Sub37c {
    char m_0[48];
    int m_30;
    int m_34;
};

class CBrowserO {
public:
    void f08817e08(const CHBString &a, const int *kind) __asm__("FUN_08817e08");
    void f08817f2c(const int *a, const int *kind) __asm__("FUN_08817f2c");
    void f08818088(const int *a, const int *kind) __asm__("FUN_08818088");
    void f08817ccc(const CHBString &a, const int *kind) __asm__("FUN_08817ccc");

private:
    char m_0[0x1c8];
    SinkO m_1c8;
    char m_1cc[0x37c - 0x1cc];
    Sub37c m_37c;
    char m_384[0x438 - 0x37c - sizeof(Sub37c)];
    NameSrcO m_438;
};

extern const CHBTraceInfo trace08817e08 __asm__("d_09cfc2a8");
extern const CHBString strA08817e08 __asm__("d_09cfc268");
extern const CHBString strB08817e08 __asm__("d_09cfc264");
extern const char msgA08817e08[] __asm__("s_09654744");
extern const char msgB08817e08[] __asm__("s_09654678");
extern const char msgC08817e08[] __asm__("s_09652f04");

void CBrowserO::f08817e08(const CHBString &a, const int *kind)
{
    CHBTrace trace(&trace08817e08);
    trace.info(msgA08817e08);
    if (*kind != 2) {
        trace.warning(msgB08817e08, *kind);
        return;
    }
    CHBString name(m_438.get());
    if (trace.isEnabled(64))
        trace.debug(msgC08817e08, name.c_str());
    if (a != strA08817e08)
        return;
    if (name != strB08817e08)
        return;
    m_1c8.run();
}

extern const CHBTraceInfo trace08817f2c __asm__("d_09cfc29c");
extern const char msgA08817f2c[] __asm__("s_09654758");
extern const char msgD08817f2c[] __asm__("s_09654768");
extern const char msgE08817f2c[] __asm__("s_09654790");
extern const char txtA08817f2c[] __asm__("s_09652998");
extern const char txtB08817f2c[] __asm__("s_096529a0");

void CBrowserO::f08817f2c(const int *a, const int *kind)
{
    CHBTrace trace(&trace08817f2c);
    trace.info(msgA08817f2c);
    if (*kind != 2) {
        trace.warning(msgB08817e08, *kind);
        return;
    }
    CHBString name(m_438.get());
    if (trace.isEnabled(64))
        trace.debug(msgC08817e08, name.c_str());
    if (name != strB08817e08)
        return;
    int v = *a;
    m_37c.m_30 = v;
    trace.info(msgD08817f2c, v ? txtA08817f2c : txtB08817f2c);
    trace.info(msgE08817f2c, m_37c.m_34);
    if (m_37c.m_30 && m_37c.m_34) {
        m_1c8.run2();
        return;
    }
}

extern const CHBTraceInfo trace08818088 __asm__("d_09cfc290");
extern const char msgA08818088[] __asm__("s_096547a0");
extern const char msgB08818088[] __asm__("s_096547b0");

void CBrowserO::f08818088(const int *a, const int *kind)
{
    CHBTrace trace(&trace08818088);
    trace.info(msgA08818088);
    if (*kind != 2) {
        trace.warning(msgB08817e08, *kind);
        return;
    }
    CHBString name(m_438.get());
    if (trace.isEnabled(64))
        trace.debug(msgC08817e08, name.c_str());
    if (name != strB08817e08)
        return;
    if (*a == 0)
        m_37c.m_34 = 1;
    trace.info(msgB08818088, *a);
    trace.info(msgD08817f2c, m_37c.m_30 ? txtA08817f2c : txtB08817f2c);
    if (m_37c.m_30 && m_37c.m_34) {
        m_1c8.run2();
        return;
    }
}

extern const CHBTraceInfo trace08817ccc __asm__("d_09cfc2b4");
extern const char msgA08817ccc[] __asm__("s_09654710");
extern const char msgB08817ccc[] __asm__("s_09654724");

void CBrowserO::f08817ccc(const CHBString &a, const int *kind)
{
    CHBTrace trace(&trace08817ccc);
    if (*kind != 2) {
        trace.warning(msgB08817e08, *kind);
        return;
    }
    CHBString name(m_438.get());
    if (trace.isEnabled(64))
        trace.debug(msgC08817e08, name.c_str());
    if (trace.isEnabled(64))
        trace.debug(msgA08817ccc, a.c_str());
    if (a != strA08817e08)
        return;
    if (name != strB08817e08)
        return;
    trace.info(msgB08817ccc);
    m_1c8.run3();
}
