/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-cse-skip-blocks -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN21CGMapNameTopTargetTMCC1Ev=0x09299018 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameCollection.h"
#include "CGMapNameManager.h"
#include "CGMapNameTopTargetTMC.h"

extern const CHBTraceInfo tracePlaceTmcSigns __asm__("d_09d85a54");
extern const char s_099fe874[] __asm__("s_099fe874");
extern const char s_099fe87c[] __asm__("s_099fe87c");
extern const char s_099fe88c[] __asm__("s_099fe88c");
extern const char s_099fe894[] __asm__("s_099fe894");

void CGMapNameManager::placeTmcSigns(int type, CGMapNameContext *view)
{
    CHBTrace trace(&tracePlaceTmcSigns);
    CGMapPlacedTmcSign *sign = 0;
    trace.info(s_099fe874, type);
    m_collection->beginTmcSigns(type);
    if (m_requestedState == StateRoute)
        m_areTmcSignsPlaced = 0;
    while ((sign = m_collection->nextTmcSign(view, type, 1, view->bufferRect()))) {
        CGMapNameTopTargetTMC *name = new CGMapNameTopTargetTMC;
        if (name) {
            trace.info(s_099fe87c, sign->x(), sign->y());
            name->m_type = type;
            name->set(view, *(const SGMapTmcSource *)sign);
            if (name->show(view, modeOf(type), m_device, validator(), 1) && m_names[type].append(name)) {
                trace.info(s_099fe88c);
                showName(name);
                sign->m_isPlaced = 1;
            } else {
                trace.info(s_099fe894);
                delete name;
                sign->m_isPlaced = 0;
            }
        }
    }
    m_areTmcSignsPlaced = 1;
}
