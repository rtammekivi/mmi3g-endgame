/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGDrawBoxC1Ev=0x08d0b728 _ZNK7CHBListI19SGMapManeuverCircleEixEi=0x09273c6c */
#include "CGDrawJob.h"
#include "CHBTrace.h"
#include "CHBList.h"

struct SGMapManeuverCircle {
    int m_x;
    int m_y;
    unsigned short m_8;
    unsigned short m_radius;
    int m_12[2];
};

extern const CHBTraceInfo traceGenerateManeuverTile __asm__("d_09d8a8bc");
extern const char s_maneuver[] __asm__("s_09a104f8");
extern const char s_noRadius[] __asm__("s_09a10514");
extern const char s_noTile[] __asm__("s_09a1052c");

void CGDrawJob::generateManeuverTile(const CHBList<SGMapManeuverCircle> &maneuvers)
{
    CHBTrace trace(&traceGenerateManeuverTile);
    CGDrawManeuverStyle *style = &m_owner->m_styles->m_maneuvers;
    if (style && style->isValid() && maneuvers.count()) {
        CGDrawBox box;
        for (int i = 0; i < maneuvers.count(); i++) {
            const SGMapManeuverCircle &maneuver = maneuvers[i];
            trace.info(s_maneuver, maneuver.m_x, maneuver.m_y, maneuver.m_radius);
            int radius = maneuver.m_radius;
            if (radius) {
                box.extend(CGDrawPoint(maneuver.m_x - radius, maneuver.m_y - radius));
                box.extend(CGDrawPoint(maneuver.m_x + maneuver.m_radius, maneuver.m_y + maneuver.m_radius));
            } else {
                trace.warning(s_noRadius);
            }
        }
        if (box.isEmpty()) {
            trace.warning(s_noTile);
            clearManeuverTile();
        } else {
            float scale = m_owner->scale();
            CGDrawVector position(box.m_values[0], box.m_values[1]);
            CGDrawPoint origin(box.m_values[0], box.m_values[1]);
            CGDrawObject *object = m_owner->m_pool->begin(scale, 0.0f, position, box, 0, 0, 3);
            object->setVisible(1);
            m_owner->m_pool->end();
            m_owner->m_pool->select(object);
            style->draw(maneuvers, origin, scale);
            m_owner->m_pool->finish();
            CGDrawObject *previous = m_owner->objectMap()->put(0, object);
            if (previous)
                m_owner->m_pool->release(previous);
        }
    } else {
        clearManeuverTile();
    }
}
