/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CMediaQuery.h"

class CMMEDSyncAutoplay;

typedef void (CMMEDSyncAutoplay::*AutoplayHandler)(int key, CMediaResultSet *result);

class CAutoplayQueries {
public:
    CMediaResultSet *select(AutoplayHandler handler, int priority, int group, const CHBString &sql, int start, int count,
                            int a, int b, const CHBVariant64 *arguments, int c) __asm__("FUN_087d04e4");
};

struct SAutoplayMedium {
    int m_0[4];
    unsigned long long mediumId;
};

class CMMEDSyncAutoplay {
public:
    void selectRootFolder() __asm__("FUN_087d0620");

private:
    int m_0[6];
    SAutoplayMedium *m_medium;
    CAutoplayQueries m_queries;
};

extern const AutoplayHandler handlerRootFolder __asm__("d_09627474");
extern const CHBTraceInfo traceAutoplaySelectRootFolder __asm__("d_09cfa474");
extern const char sMMEDSyncAutoplaySelectRootFolderOfMedium[] __asm__("s_09627428");
extern const char sDSSelectRootFolder[] __asm__("s_09627460");

void CMMEDSyncAutoplay::selectRootFolder()
{
    CHBTrace trace(&traceAutoplaySelectRootFolder);
    if (trace.isEnabled(64))
        trace.debug(sMMEDSyncAutoplaySelectRootFolderOfMedium, m_medium->mediumId);
    CHBVariantListBuilder builder(2, 1);
    builder.append(CHBVariant64(m_medium->mediumId));
    builder.append(CHBVariant64(m_medium->mediumId));
    CHBVariant64 arguments(builder.list());
    CHBString sql(sDSSelectRootFolder);
    m_queries.select(handlerRootFolder, 0, -1, sql, 0, -1, 0, 0, &arguments, -1);
}
