/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGPathStepperSpline4saveEv=0x08d008c8 _ZN19CGPathStepperSpline7restoreEv=0x08d00906 _ZN19CGPathStepperSpline7advanceER12CGFixedValue=0x08d00d14 _ZNK19CGPathStepperSpline6scaledEii=0x08d00e18 _ZN19CGPathStepperSpline5visitEPFviiPvES0_=0x08d011b8 */
#include "CGPathStepperSpline.h"

extern const char s_0982e534[] __asm__("s_0982e534");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void CGPathStepperSpline::save()
{
    m_savedPosition = m_position;
}

void CGPathStepperSpline::restore()
{
    m_position = m_savedPosition;
}

void CGPathStepperSpline::advance(CGFixedValue &remaining)
{
    if (!(remaining >= CGFixedValue(0)))
        hbAssertFailed(490, s_0982e534);
    while (remaining > CGFixedValue(0)) {
        m_position.m_offset = m_position.m_offset + remaining;
        if (m_position.m_index < 0) {
            if (m_position.m_offset > CGFixedValue(0)) {
                remaining = m_position.m_offset;
                m_position.m_index = 0;
            } else {
                remaining = CGFixedValue(0);
            }
        } else if (m_position.m_index <= m_pointCount) {
            if (m_position.m_offset > CGFixedValue(SectionResolution)) {
                m_position.m_index++;
                remaining = m_position.m_offset - CGFixedValue(SectionResolution);
                m_position.m_offset = CGFixedValue(0);
                if (m_position.m_index > m_pointCount)
                    remaining = remaining / m_sections[m_position.m_index - 1].m_factor;
            } else {
                remaining = CGFixedValue(0);
            }
        } else {
            remaining = CGFixedValue(0);
        }
    }
}

CGFixedValue CGPathStepperSpline::scaled(int index, int distance) const
{
    if (int isInside = index <= m_pointCount && index >= 0)
        return m_sections[index].m_factor * CGFixedValue(distance);
    return CGFixedValue(distance);
}

void CGPathStepperSpline::visit(void (*visitor)(int x, int y, void *context), void *context)
{
    if (!visitor)
        return;
    save();
    m_position.m_index = 0;
    m_position.m_offset = CGFixedValue(0);
    update();
    do {
        move(0);
        visitor(pixelX(), pixelY(), context);
    } while (m_position.m_index <= m_pointCount);
    m_position.m_index = 0;
    m_position.m_offset = CGFixedValue(0);
    do {
        update();
        visitor(pixelX() - 1, pixelY(), context);
        visitor(pixelX() + 1, pixelY(), context);
        visitor(pixelX(), pixelY() - 1, context);
        visitor(pixelX(), pixelY() + 1, context);
        m_position.m_index++;
    } while (m_position.m_index <= m_pointCount);
    restore();
}
