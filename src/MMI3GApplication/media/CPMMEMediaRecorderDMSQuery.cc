/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo traceQ57ec __asm__("d_09cf97bc");
extern const CHBTraceInfo traceQ5b08 __asm__("d_09cf975c");
extern const CHBTraceInfo traceQ5bb0 __asm__("d_09cf9750");
extern const char sqlQ57ec[] __asm__("s_09603e20");
extern const char sqlQ5b08[] __asm__("s_09603f34");
extern const char sqlQ5bb0[] __asm__("s_09603f80");
extern const char msgQ57ec[] __asm__("s_09603e30");
extern const char msgQ5b08[] __asm__("s_09603ef8");
extern const char msgQ5bb0[] __asm__("s_09603f50");

class CPMMERecorderQuery {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int execute(void *listener, const CHBString &sql, int a, int b, int c, int d, int e, int f);
};

class CPMMEMediaRecorderDMS {
public:
    void query57ec() __asm__("FUN_087a57ec");
    void query5b08() __asm__("FUN_087a5b08");
    void query5bb0() __asm__("FUN_087a5bb0");

private:
    char m_0[8];
    CPMMERecorderQuery *m_8;
    int m_12;
    char m_16[24];
    int m_40;
    char m_44[4];
    int m_48;
};

void CPMMEMediaRecorderDMS::query57ec()
{
    CHBTrace trace(&traceQ57ec);
    CPMMERecorderQuery *q = m_8;
    if (q) {
        m_12 = q->execute(this, CHBString(sqlQ57ec), 0, -1, 0, 0, 0, -1);
    } else {
        trace.info(msgQ57ec);
    }
}

void CPMMEMediaRecorderDMS::query5b08()
{
    CHBTrace trace(&traceQ5b08);
    trace.info(msgQ5b08);
    CPMMERecorderQuery *q = m_8;
    if (q) {
        m_40 = q->execute(this, CHBString(sqlQ5b08), 0, -1, 0, 0, 0, -1);
    } else {
        trace.error(msgQ57ec);
    }
}

void CPMMEMediaRecorderDMS::query5bb0()
{
    CHBTrace trace(&traceQ5bb0);
    trace.info(msgQ5bb0);
    CPMMERecorderQuery *q = m_8;
    if (q) {
        m_48 = q->execute(this, CHBString(sqlQ5bb0), 0, -1, 0, 0, 0, -1);
    } else {
        trace.error(msgQ57ec);
    }
}
