/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ejj=0x08328e10 _ZN12CHBVariant64D1Ev=0x08305d40 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFolderQuery __asm__("d_09cfa078");
extern const char sqlFolderQuery[] __asm__("s_09610788");

class CHBVariant64 {
public:
    CHBVariant64(unsigned lo, unsigned hi);
    ~CHBVariant64();

private:
    int m_0;
    int m_4;
};

class CPMMEFolderQueryHolder {
public:
    void run(void *dms, const CHBString &sql, int a, int b, int c, int d, const CHBVariant64 &v, int e) __asm__("FUN_087a4f48");
};

class CPMMEFolderQueryKey {
public:
    unsigned get() __asm__("FUN_087b77a8");
};

class CPMMEPlayerFolderCtrlQuery {
public:
    void runQuery(const int &a, const int &b) __asm__("FUN_087b952c");

    char m_pad0[0x408];
    void *m_dms;
    char m_pad40c[0x46c - 0x40c];
    CPMMEFolderQueryKey m_46c;
    char m_pad46d[0x4ac - 0x46d];
    CPMMEFolderQueryHolder m_4ac;
};

void CPMMEPlayerFolderCtrlQuery::runQuery(const int &a, const int &b)
{
    CHBTrace trace(&traceFolderQuery);
    CHBString sql(sqlFolderQuery);
    CHBVariant64 key(m_46c.get(), 0);
    m_4ac.run(m_dms, sql, a, b, 0, 0, key, -1);
}
