/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDblSelect __asm__("d_09cf97b0");
extern const char msgDblSelectA[] __asm__("s_09603e40");
extern const char msgDblSelectB[] __asm__("s_09603e68");
extern const char sqlDblSelect[] __asm__("s_09603e94");
extern const char msgDblNoFacade[] __asm__("s_09603e30");
extern const char msgDblBusy[] __asm__("s_09603ea4");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEDblFacade {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, const void *deps, int c,
                            const CHBVariant64 *key, int e);
};

class CPMMEPlayerDBLCtrlSelect {
public:
    void select(long long id) __asm__("FUN_087a5884");

    char m_pad0[8];
    CPMMEDblFacade *m_facade;
    int m_pad12;
    int m_cookie;
};

void CPMMEPlayerDBLCtrlSelect::select(long long id)
{
    CHBTrace trace(&traceDblSelect);
    trace.info(msgDblSelectA);
    if (m_cookie == 0) {
        if (m_facade != 0) {
            CHBVariant64 key(id);
            trace.info(msgDblSelectB, id);
            m_cookie = m_facade->selectQuery(this, CHBString(sqlDblSelect), 0, -1, 0, 0, &key, -1);
        } else {
            trace.info(msgDblNoFacade);
        }
    } else {
        trace.info(msgDblBusy);
    }
}
