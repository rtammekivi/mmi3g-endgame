/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CMediaQuery.h"

extern const CHBTraceInfo traceQueryExecutorSelect __asm__("d_09cf9d2c");
extern const char sNotEnabled[] __asm__("s_0960cc74");
extern const char sFailedToExecute[] __asm__("s_0960cc98");
extern const char sIgnoredQuery[] __asm__("s_0960cccc");
extern const char sNoDmsFacade[] __asm__("s_0960cd24");

class CPMMEPlayerLastModesManager;

typedef void (CPMMEPlayerLastModesManager::*LastModesQueryHandler)(int id, CMediaResultSet *result);

struct SLastModesQuery {
    LastModesQueryHandler handler;
    int id;
    int count;
};

class CLastModesQueryMap {
public:
    SLastModesQuery &at(int i) __asm__("FUN_087b43a4");
    int insert(CMediaResultSet *const &result, const SLastModesQuery &query) __asm__("FUN_087b4d54");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[9];
};

class CLastModesQueryExecutor {
public:
    CMediaResultSet *select(LastModesQueryHandler handler, int id, int count, const CHBString &sql, int start, int a,
                            int b, int c, int d, int e) __asm__("FUN_087b4d90");

private:
    void prepare() __asm__("FUN_087b36e4");

    int m_0[2];
    CLastModesQueryMap m_queries;
    CMediaDMSFacade *m_dmsFacade;
    int m_enabled;
};

CMediaResultSet *CLastModesQueryExecutor::select(LastModesQueryHandler handler, int id, int count,
                                                 const CHBString &sql, int start, int a, int b, int c, int d, int e)
{
    CHBTrace trace(&traceQueryExecutorSelect);
    if (!m_enabled) {
        trace.error(sNotEnabled);
        return 0;
    }
    CMediaResultSet *result = 0;
    if (id >= 0) {
        for (int i = 0; i < m_queries.size(); i++) {
            if (m_queries.at(i).id == id) {
                trace.error(sIgnoredQuery, sql.c_str(), id);
                return result;
            }
        }
    }
    prepare();
    if (m_dmsFacade != 0) {
        result = m_dmsFacade->selectQuery((CMediaDMSListener *)this, sql, start, a, b, c, (const CHBVariant64 *)d, e);
        if (result != 0) {
            SLastModesQuery query;
            query.handler = handler;
            query.id = id;
            query.count = count;
            m_queries.insert(result, query);
        } else {
            trace.error(sFailedToExecute, sql.c_str());
        }
    } else {
        trace.error(sNoDmsFacade);
    }
    return result;
}
