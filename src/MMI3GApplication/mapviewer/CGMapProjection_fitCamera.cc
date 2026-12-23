/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGMapProjection.h"

void CGMapProjection::fitCamera(const CGProjectionViewport &box, CGProjectionCamera &camera, int margin) const
{
    float factor = m_scale / m_size.width();
    float width = (unsigned)(m_size.width() - (2 * margin + m_areaSize.width() + m_areaOffset.width())) * factor;
    float height = (unsigned)(m_size.height() - (2 * margin + m_areaSize.height() + m_areaOffset.height())) * factor;
    float scaleX = box.width() / width;
    float scaleY = box.height() / height;
    camera.m_scale = scaleX;
    if (scaleY > scaleX)
        camera.m_scale = scaleY;
    double x = (box.left() + box.right()) * 0.5;
    double y = (box.top() + box.bottom()) * 0.5;
    double sine = _Sin(-camera.m_rotation, 0);
    double cosine = _Sin(-camera.m_rotation, 1);
    camera.setOffset(CGProjectionSize((int)(x * cosine - y * sine), (int)(x * sine + y * cosine)));
}
