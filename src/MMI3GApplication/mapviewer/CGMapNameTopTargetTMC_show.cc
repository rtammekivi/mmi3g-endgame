/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a005e0"
#include "CHBTrace.h"
#include "CGMapNameTopTargetTMC.h"

extern const CHBTraceInfo traceShow __asm__("d_09d85d60");
extern const char textRemoved[] __asm__("s_09a005fc");
extern const char textHit[] __asm__("s_09a00614");
extern const char textInvalid[] __asm__("s_09a00624");
extern const char textSecondCheck[] __asm__("s_09a0064c");
extern const char textOverlap[] __asm__("s_09a00660");

int CGMapNameTopTargetTMC::show(CGMapNameContext *view, int mode, CGMapNameDrawContext *context, CGMapNameValidator *const names, int isOthersRemoved)
{
    CHBTrace trace(&traceShow);
    trace.info(textRemoved, isOthersRemoved);
    enum { HitCount = 5 };
    SGMapCollisionHit hits[HitCount];
    int i;
    if (check(view->m_collision, (int)hits, HitCount) == CGMapCollision::ResultOccupied) {
        if (isOthersRemoved) {
            if (trace.isEnabled(8)) {
                for (i = HitCount - 1; i >= 0; i--) {
                    if (hits[i].m_name)
                        trace.info(textHit, i, hits[i].m_name->m_type);
                }
            }
            int isFixed = 0;
            for (i = HitCount - 1; i >= 0; i--) {
                if (hits[i].m_name) {
                    isFixed = isFixed || !hits[i].m_isRemovable;
                    if (m_type <= TypeTmc && hits[i].m_name->m_type <= TypeTmc) {
                        trace.info(textOverlap);
                        return 0;
                    }
                }
            }
            if (!isFixed) {
                for (i = HitCount - 1; i >= 0; i--) {
                    if (hits[i].m_name) {
                        if (names->isValid(hits[i].m_name)) {
                            CGMapName *name = hits[i].m_name;
                            view->m_collision->remove(name);
                            name->release(context);
                            name->m_flag1 = 0;
                            for (int j = HitCount - 1; j >= 0; j--) {
                                if (hits[j].m_name == name)
                                    hits[j].m_name = 0;
                            }
                        } else {
                            trace.error(textInvalid);
                        }
                    }
                }
                if (check(view->m_collision, 0, 0) == CGMapCollision::ResultOccupied) {
                    trace.info(textSecondCheck);
                    return 0;
                }
            }
        } else {
            return 0;
        }
    }
    if (mode == 1)
        projectScale(view, &m_faceScale, &m_faceAnchor.m_x, &m_faceAnchor.m_y, &m_position);
    m_zoom = view->m_zoom;
    return 1;
}
