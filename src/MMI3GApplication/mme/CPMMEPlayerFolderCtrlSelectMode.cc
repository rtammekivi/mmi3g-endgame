/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderSelectMode __asm__("d_09cf9f70");
extern const char msgFolderSelectMode[] __asm__("s_09610444");
extern const char sqlFolderSelectMode[] __asm__("s_0960fe54");
extern const char sqlFolderSelectModeA[] __asm__("s_09610478");
extern const char sqlFolderSelectModeB[] __asm__("s_096104c8");
extern const char msgNoDmsMode[] __asm__("s_096104e4");

class CHBVariant64 {
public:
    CHBVariant64(long long v);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderDmsMode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int selectQuery(void *listener, const CHBString &query, int a, int b, const void *deps, int c,
                            const CHBVariant64 *key, int e);
};

class CPMMEPlayerFolderCtrlSelectMode {
public:
    void selectMode(const long long &id) __asm__("FUN_087b8d54");

    char m_pad0[0x3a8];
    int m_mode;
    char m_pad3ac[0x408 - 0x3ac];
    CPMMEFolderDmsMode *m_dms;
    char m_pad40c[0x47c - 0x40c];
    struct {
        char m_pad0[36];
        int m_cookie;
    } m_47c;
};

void CPMMEPlayerFolderCtrlSelectMode::selectMode(const long long &id)
{
    CHBTrace trace(&traceFolderSelectMode);
    if (m_47c.m_cookie == 0) {
        trace.info(msgFolderSelectMode, id);
        CHBVariant64 key(id);
        CHBString sql(sqlFolderSelectMode);
        if (m_mode == 0)
            sql = sqlFolderSelectModeA;
        else
            sql = sqlFolderSelectModeB;
        if (m_dms != 0)
            m_47c.m_cookie = m_dms->selectQuery((char *)this + 4, sql, 0, -1, 0, 0, &key, -1);
        else
            trace.error(msgNoDmsMode);
    }
}
