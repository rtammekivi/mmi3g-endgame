/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSelectC __asm__("d_09cf9fd0");
extern const char sqlFolderSelectC[] __asm__("s_096107d0");
extern const char msgNoDmsSelect[] __asm__("s_096104e4");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderDmsId {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, const void *deps, int c,
                            const CHBVariant64 *key, int e);
};

class CPMMEPlayerFolderCtrlSelectId {
public:
    void selectC(const long long &id) __asm__("FUN_087b95ec");

    char m_pad0[0x408];
    CPMMEFolderDmsId *m_dms;
    char m_pad40c[0x47c - 0x40c];
    struct {
        int m_0;
        int m_cookieB;
        char m_pad8[20];
        int m_cookieA;
        int m_cookieC;
    } m_47c;
};

void CPMMEPlayerFolderCtrlSelectId::selectC(const long long &id)
{
    CHBTrace trace(&traceFolderSelectC);
    if (m_47c.m_cookieC == 0) {
        CHBVariant64 key(id);
        CHBString sql(sqlFolderSelectC);
        if (m_dms != 0)
            m_47c.m_cookieC = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        else
            trace.error(msgNoDmsSelect);
    }
}
