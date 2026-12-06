/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSelectFirst __asm__("d_09cfa06c");
extern const char msgFolderStop[] __asm__("s_096106ac");
extern const char sqlFolderSelectFirst[] __asm__("s_096106dc");
extern const char msgNoDmsFirst[] __asm__("s_096104e4");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderDmsFirst {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, const void *deps, int c,
                            const CHBVariant64 *key, int e);
};

class CPMMEPlayerFolderCtrlSelectFirst {
public:
    void stopQuery(int *cookie) __asm__("FUN_0879cea0");
    void selectFirst(const long long &id) __asm__("FUN_087b9270");

    char m_pad0[0x408];
    CPMMEFolderDmsFirst *m_dms;
    char m_pad40c[0x47c - 0x40c];
    struct {
        char m_pad0[24];
        int m_cookieA;
        int m_cookieB;
    } m_47c;
    char m_pad49c[0x5dc - 0x49c];
    long long m_current;
};

void CPMMEPlayerFolderCtrlSelectFirst::selectFirst(const long long &id)
{
    CHBTrace trace(&traceFolderSelectFirst);
    if (id != m_current) {
        if (m_47c.m_cookieA != 0 || m_47c.m_cookieB != 0) {
            trace.info(msgFolderStop, m_current, id);
            stopQuery(&m_47c.m_cookieA);
            stopQuery(&m_47c.m_cookieB);
        }
    }
    if (m_47c.m_cookieA == 0) {
        CHBVariant64 key(id);
        CHBString sql(sqlFolderSelectFirst);
        if (m_dms != 0) {
            m_current = id;
            m_47c.m_cookieA = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        } else {
            trace.error(msgNoDmsFirst);
        }
    }
}
