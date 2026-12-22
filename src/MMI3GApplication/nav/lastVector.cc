/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

struct SStartVector {
    int m_way;
    int m_twid;
    int m_databaseId;
};

extern SStartVector lastVector __asm__("d_09a32d70");
extern SStartVector previousVector __asm__("d_09cafd18");
extern STraceChannel tracePosition __asm__("d_09cb7b24");

extern const char s_newVector[] __asm__("s_0945dbe0");
extern const char s_sameVector[] __asm__("s_0945dc2c");
extern const char s_position[] __asm__("s_0945dc84");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int routeId(CRGRouteList *list) __asm__("FUN_082976f8");
int setLastVector(int way) __asm__("FUN_0829c670");

int setLastVector(int way)
{
    int isChanged = 0;
    int databaseId = routeId(routeList());
    int twid = routeList()->elementId(way);
    if (lastVector.m_databaseId != databaseId) {
        if (lastVector.m_databaseId > 0) {
            previousVector.m_twid = lastVector.m_twid;
            previousVector.m_way = lastVector.m_way;
            previousVector.m_databaseId = lastVector.m_databaseId;
            isChanged = 1;
            rgTrace(&traceInfo, s_newVector, previousVector.m_databaseId, databaseId, previousVector.m_twid, twid, previousVector.m_way, way);
        } else {
            rgTrace(&traceInfo, s_sameVector, previousVector.m_databaseId, databaseId, previousVector.m_twid, twid, previousVector.m_way, way);
        }
        lastVector.m_databaseId = databaseId;
    }
    if (twid != lastVector.m_twid || way != lastVector.m_way)
        rgTrace(&tracePosition, s_position, lastVector.m_way, lastVector.m_twid & 0xffff7ffe, lastVector.m_twid & 1, way, twid & 0xffff7ffe, twid & 1);
    lastVector.m_way = way;
    lastVector.m_twid = twid;
    return isChanged;
}
