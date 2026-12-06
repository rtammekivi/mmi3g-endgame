/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePresQuery __asm__("d_09cfa240");
extern const char sqlPresQuery[] __asm__("s_09613d18");

class CPMMEPresQueryHolder {
public:
    int state() __asm__("FUN_087a4f10");
    void run(void *dms, const CHBString &sql, int a, int b, int c, int d, const void *key, int e) __asm__("FUN_087a4f48");
};

class CPMMEPlayerPresCtrlQuery {
public:
    void query(const int &a, const int &b) __asm__("FUN_087c3294");

    char m_pad0[0x408];
    void *m_dms;
    char m_pad40c[0x4ac - 0x40c];
    CPMMEPresQueryHolder m_holder;
};

void CPMMEPlayerPresCtrlQuery::query(const int &a, const int &b)
{
    CHBTrace trace(&tracePresQuery);
    if (m_holder.state() == 0) {
        CHBString sql(sqlPresQuery);
        m_holder.run(m_dms, sql, a, b, 0, 0, 0, -1);
    }
}
