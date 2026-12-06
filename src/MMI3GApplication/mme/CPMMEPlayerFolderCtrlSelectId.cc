/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSelectA __asm__("d_09cfa090");
extern const CHBTraceInfo traceFolderSelectB __asm__("d_09cfa0cc");
extern const char sqlFolderSelectA[] __asm__("s_09610694");
extern const char sqlFolderSelectB[] __asm__("s_09610728");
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
    void selectA(const long long &id) __asm__("FUN_087b91a8");
    void selectB(const long long &id) __asm__("FUN_087b9464");

    char m_pad0[0x408];
    CPMMEFolderDmsId *m_dms;
    char m_pad40c[0x47c - 0x40c];
    struct {
        int m_0;
        int m_cookieB;
        char m_pad8[20];
        int m_cookieA;
    } m_47c;
};

void CPMMEPlayerFolderCtrlSelectId::selectA(const long long &id)
{
    CHBTrace trace(&traceFolderSelectA);
    if (m_47c.m_cookieA == 0) {
        CHBVariant64 key(id);
        CHBString sql(sqlFolderSelectA);
        if (m_dms != 0)
            m_47c.m_cookieA = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        else
            trace.error(msgNoDmsSelect);
    }
}

void CPMMEPlayerFolderCtrlSelectId::selectB(const long long &id)
{
    CHBTrace trace(&traceFolderSelectB);
    if (m_47c.m_cookieB == 0) {
        CHBVariant64 key(id);
        CHBString sql(sqlFolderSelectB);
        if (m_dms != 0)
            m_47c.m_cookieB = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        else
            trace.error(msgNoDmsSelect);
    }
}
