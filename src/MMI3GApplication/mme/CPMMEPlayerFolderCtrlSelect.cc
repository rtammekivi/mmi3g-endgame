/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSelect __asm__("d_09cf9ee0");
extern const char sqlFolderSelect[] __asm__("s_096106f4");
extern const char msgNoDms[] __asm__("s_096104e4");

class CHBVariant64 {
public:
    CHBVariant64(int v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderDms {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, const void *deps, int c,
                            const CHBVariant64 *key, int e);
};

class CPMMEPlayerFolderCtrlSelect {
public:
    void select() __asm__("FUN_087b93a4");

    char m_pad0[0x28];
    int m_cookie;
    char m_pad2c[0x408 - 0x2c];
    CPMMEFolderDms *m_dms;
    char m_pad40c[0x418 - 0x40c];
    int m_key;
};

void CPMMEPlayerFolderCtrlSelect::select()
{
    CHBTrace trace(&traceFolderSelect);
    if (m_cookie == 0) {
        CHBString sql(sqlFolderSelect);
        CHBVariant64 key(m_key);
        if (m_dms != 0)
            m_cookie = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        else
            trace.error(msgNoDms);
    }
}
