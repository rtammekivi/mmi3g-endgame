/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CMediaQuery.h"

class CPMMEPlayerLastModesManager;

typedef void (CPMMEPlayerLastModesManager::*LastModesQueryHandler)(int id, CMediaResultSet *result);

class CLastModesQueryExecutor {
public:
    CMediaResultSet *select(LastModesQueryHandler handler, int id, int count, const CHBString &sql, int start, int a,
                            int b, int c, int d, int e) __asm__("FUN_087b4d90");

private:
    int m_0[14];
};

class CPMMEPlayerLastModesManager {
public:
    void queryTracksessions() __asm__("FUN_087b4ecc");

private:
    char m_0[0xa0];
    int m_loaded;
    CLastModesQueryExecutor m_executor;
};

extern const LastModesQueryHandler onTracksessions __asm__("d_0960cda8");
extern const CHBTraceInfo traceQueryTracksessions __asm__("d_09cf9c6c");
extern const char sQueryingTracksessions[] __asm__("s_0960cd48");
extern const char sqlTracksessions[] __asm__("s_0960cd80");
extern const char sNotLoaded[] __asm__("s_0960cdb0");

void CPMMEPlayerLastModesManager::queryTracksessions()
{
    CHBTrace trace(&traceQueryTracksessions);
    if (m_loaded) {
        trace.info(sQueryingTracksessions);
        CHBString sql(sqlTracksessions);
        m_executor.select(onTracksessions, 1, -1, sql, 0, -1, 0, 0, 0, -1);
    } else {
        trace.warning(sNotLoaded);
    }
}
