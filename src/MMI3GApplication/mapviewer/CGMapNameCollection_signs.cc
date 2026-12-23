/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI18CGMapPlacedTmcSignEixEi=0x09282134 _ZNK7CHBListI12SGMapTmcSignEixEi=0x092843a4 _ZN7CHBListI18CGMapPlacedTmcSignE6removeEii=0x09284c6c _ZN7CHBListI18CGMapPlacedTmcSignE6insertEiiPKS0_=0x09284dd4 _ZN18CGMapPlacedTmcSignC1Ev=0x092a3338 _ZN18CGMapPlacedTmcSignD1Ev=0x092a3304 _ZN7CHBListIiEaSERKS0_=0x0808ab5c */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

extern const CHBTraceInfo traceSetTmcSigns __asm__("d_09d85988");
extern const char s_099fe0c4[] __asm__("s_099fe0c4");
extern const char s_099fe0fc[] __asm__("s_099fe0fc");
extern const char s_099fe108[] __asm__("s_099fe108");

int CGMapNameCollection::setTmcSigns(CGMapNameContext *view, const CHBList<SGMapTmcSign> &signs)
{
    CHBTrace trace(&traceSetTmcSigns);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < signs.count(); i++)
            trace.info(s_099fe0c4, i, signs[i].x(), signs[i].y(), signs[i].eventCode(), signs[i].isOnRoute(), signs[i].messageId());
    }
    int isChanged = 0;
    const CGMapNameRect &area = view->bufferRect();
    int isOnRoute = 0;
    do {
        CHBList<CGMapPlacedTmcSign> &placed = isOnRoute ? m_routeTmcSigns : m_tmcSigns;
        for (int i = placed.count() - 1; i >= 0; i--) {
            int j = signs.count() - 1;
            for (; j >= 0; j--) {
                if (signs[j] == placed[i].m_sign)
                    break;
            }
            if (j < 0) {
                if (!isChanged)
                    isChanged = area.contains(placed[i].m_sign.m_position);
                placed.remove(i, i);
            }
        }
        isOnRoute ^= 1;
    } while (isOnRoute == 1);
    int positions[2] = {0, 0};
    for (int i = 0; i < signs.count(); i++) {
        CHBList<CGMapPlacedTmcSign> &placed = signs[i].m_isOnRoute ? m_routeTmcSigns : m_tmcSigns;
        int &next = positions[signs[i].m_isOnRoute ? 1 : 0];
        int j = placed.count() - 1;
        for (; j >= 0; j--) {
            if (signs[i] == placed[j].m_sign)
                break;
        }
        if (j < 0) {
            CGMapPlacedTmcSign sign;
            if (!isChanged)
                isChanged = area.contains(signs[i].m_position);
            sign.m_sign = signs[i];
            sign.m_isPlaced = 0;
            sign.m_style = 0;
            sign.m_type = !signs[i].m_isOnRoute;
            placed.insert(next, 1, &sign);
            next++;
        } else {
            next = j + 1;
        }
    }
    if (trace.isEnabled(8)) {
        isOnRoute = 0;
        do {
            CHBList<CGMapPlacedTmcSign> &placed = isOnRoute ? m_routeTmcSigns : m_tmcSigns;
            trace.info(s_099fe0fc, isOnRoute);
            for (int i = placed.count() - 1; i >= 0; i--)
                trace.info(s_099fe108, i, placed[i].x(), placed[i].y(), placed[i].code(), placed[i].messageId());
            isOnRoute ^= 1;
        } while (isOnRoute == 1);
    }
    return isChanged;
}
