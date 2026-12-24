/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGMapProjection.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09d8a844");
extern const char textRotation[] __asm__("s_09a0f830");
extern const char textPosition[] __asm__("s_09a0f848");
extern const char textScale[] __asm__("s_09a0f868");
extern const char textMatrix[] __asm__("s_09a0f878");
extern const char textSize[] __asm__("s_09a0f8a4");

void CGMapProjection::update()
{
    CHBTrace trace(&traceUpdate);
    trace.info(textRotation, m_camera.m_rotation);
    trace.info(textPosition, m_camera.m_center.m_x, m_camera.m_center.m_y);
    trace.info(textScale, m_pixelSize);
    CGProjectionPoint center(m_camera.center());
    center.m_x *= m_longitudeScale;
    m_transform.reset();
    m_transform.stretch(m_longitudeScale, 1.0);
    m_transform.translate(CGProjectionPoint(-center.x(), -center.y()));
    m_transform.rotate(m_camera.m_rotation * (Pi / 180.0));
    m_heading = -m_camera.m_rotation;
    m_transform.stretch(1.0 / m_pixelSize, -1.0 / m_pixelSize);
    CGProjectionPoint car((int)m_carOffset.x(), (int)m_carOffset.y());
    m_transform.translate(car);
    if (m_transform.hasSameScale(m_translation))
        m_transform.snapTo(m_translation);
    else
        m_translation = m_transform;
    m_inverse = m_transform.inverse();
    for (int row = 0; row < 2; row++) {
        for (int column = 0; column < 3; column++)
            trace.info(textMatrix, row, column, m_transform.value(row, column));
    }
    trace.info(textSize, m_viewport.width(), m_viewport.height());
}
