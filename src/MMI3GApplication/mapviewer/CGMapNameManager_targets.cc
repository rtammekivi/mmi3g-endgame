/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN21CGMapNameTopTargetTMCC1Ev=0x09299018 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"

extern const CHBTraceInfo traceFindTopTargetPositions __asm__("d_09d85a48");
extern const char s_099fe834[] __asm__("s_099fe834");
extern const char s_099fe850[] __asm__("s_099fe850");
extern const char s_099fe864[] __asm__("s_099fe864");

void CGMapNameManager::placeTargets(CGMapNameContext *view)
{
    CHBTrace trace(&traceFindTopTargetPositions);
    m_collection->beginTargets(0);
    CGMapPlacedTarget *target;
    while ((target = m_collection->nextTarget(view, 1, view->bufferRect()))) {
        trace.info(s_099fe850, target->m_type, target->m_target.m_x, target->m_target.m_y);
        CGMapNameTopTargetTMC *name = new CGMapNameTopTargetTMC;
        if (name) {
            name->m_type = 9;
            name->set(view, *(const SGMapTmcMessageSource *)target);
            if (name->show(view, m_modes[9], m_device, validator(), 1) && appendName(name, 9)) {
                trace.info(s_099fe834);
                showName(name);
                target->m_isPlaced = 1;
            } else {
                trace.info(s_099fe864);
                delete name;
                target->m_isPlaced = 0;
            }
        }
    }
}
