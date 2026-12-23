/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI12CGMapPoiInfoEixEi=0x08114348 */
#include "CGMapPosInfoCollector.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePositionInfos __asm__("d_09d0ecec");
extern const char s_positionInfo[] __asm__("s_098352e4");

struct CGMapPositionInfos {
    int m_0[3];
    CHBList<CGMapPoiInfo> m_infos;
};

void traceInfos(void *view, CGMapPositionInfos &infos) __asm__("FUN_08d452e4");

void traceInfos(void *, CGMapPositionInfos &infos)
{
    CHBTrace trace(&tracePositionInfos);
    CHBList<CGMapPoiInfo> &list = infos.m_infos;
    for (int i = 0; i < list.count(); i++)
        trace.info(s_positionInfo, list[i].m_name.c_str(), list[i].m_country.c_str());
}
