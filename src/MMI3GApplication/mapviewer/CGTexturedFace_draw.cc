/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 sqrtf=0x08049788 _FSin=0x0804a10c */
#include "CGFaceRenderer.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char texturedFaceFile[] __asm__("s_09a02390");

extern "C" {
float sqrtf(float value);
float _FSin(float value, unsigned quadrant);
}

void CGTexturedFace::draw(CGFaceRenderer *renderer, float yaw, float pitch, const SGFacePosition &position, int isShadow)
{
    if (isShadow && (!m_hasShadow || m_kind == 1))
        return;
    if (!(m_alpha > 0.01f)) {
        if (!m_isKept)
            goto done;
        if (isShadow)
            goto done;
    }
    {
        SGFaceCorners corners;
        if (m_background) {
            if (!isShadow) {
                float x = m_background->width() * m_scale * -0.5f;
                float y = 0;
                float angle = pitch;
                if (m_backgroundKind == 1) {
                    y = m_background->height() * m_scale * -0.5f;
                    angle = 0;
                }
                setCorners(&corners, renderer, *m_background, x, y);
                if (!renderer->selectTexture(m_background))
                    hbAssertFailed(369, texturedFaceFile);
                drawCorners(&corners, m_background, position, yaw, angle, isShadow, m_backgroundKind == 0);
            }
        }
        float x;
        float y = 0;
        float angle = pitch;
        if (m_kind == 1) {
            float width = m_texture->width() * m_scale;
            float height = m_texture->height() * m_scale;
            x = width * -0.5f;
            y = height * -0.5f;
            angle = 0;
        } else if (m_kind == 2) {
            angle = 90;
            x = m_anchorX * m_scale;
        } else {
            float cosine = _FSin(pitch / 57.2957764f, 1);
            x = m_anchorX * m_scale;
            y = m_anchorY * m_scale * cosine;
        }
        setCorners(&corners, renderer, *m_texture, x, y);
        if (!renderer->selectTexture(m_texture))
            hbAssertFailed(403, texturedFaceFile);
        drawCorners(&corners, m_texture, position, yaw, angle, isShadow, 0);
    }
done:
    return;
}

void CGTexturedFace::drawFading(CGFaceRenderer *renderer, float yaw, float pitch, const SGFacePosition &eye, const SGFaceCenter &center, float radius,
                                int isShadow)
{
    if (isShadow && !m_hasShadow)
        return;
    SGFacePosition position = m_position;
    if (m_isKept && m_distance > 0 && squareDistance(position, center) > radius * radius) {
        SGFacePosition ray = position - eye;
        SGFaceVector offset(eye.x() - center.x(), eye.y() - center.y());
        float a = ray.x() * ray.x() + ray.y() * ray.y();
        float b = 2 * (offset.x() * ray.x() + offset.y() * ray.y());
        float c = offset.x() * offset.x() + offset.y() * offset.y() - radius * radius;
        float p = b / a;
        float q = c / a;
        float root = sqrtf(p * p * 0.25f - q);
        position = eye + ray * (p * -0.5f + root);
    }
    draw(renderer, yaw, pitch, position, isShadow);
}
