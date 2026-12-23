/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Sin=0x080490c0 _ZN11SGGlobeHintC1Ev=0x093c5544 */
#include "CGGlobeRenderer.h"

extern "C" double _Sin(double angle, unsigned quadrant);

void CGGlobeLight::place(const SGGlobeVector &position, float angle, double scale, const CGGlobeListener *listener)
{
    m_position = position;
    if (listener) {
        SGGlobeHint hint;
        float height;
        if (listener->heightAt(position, height, hint))
            m_height = height;
        SGGlobeVector offset(0, 0);
        double radius = m_radius / scale;
        for (int i = 0; i < m_count; i++) {
            double turn = i * 3.14159265358979323846 * 2;
            offset.m_x = _Sin(turn / m_count, 0) * radius;
            offset.m_y = _Sin(turn / m_count, 1) * radius;
            hint = SGGlobeHint();
            bool isHigher = listener->heightAt(SGGlobeVector(position.m_x + offset.m_x, position.m_y + offset.m_y), height, hint)
                && height > m_height;
            if (isHigher)
                m_height = height;
        }
    } else {
        m_height = 0;
    }
    m_angle = angle;
    m_scale = scale;
}
