/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 sqrtf=0x08049788 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGFaceRenderer.h"

extern "C" float sqrtf(float value);

extern const CHBTraceInfo traceDrawOn __asm__("d_09d89058");
extern const CHBTraceInfo traceDrawScreenFace __asm__("d_09d8907c");
extern const char worldFormat[] __asm__("s_09a02434");
extern const char windowFormat[] __asm__("s_09a02400");
extern const char depthScaleFormat[] __asm__("s_09a02484");
extern const char bottomLeftFormat[] __asm__("s_09a024a8");
extern const char bottomRightFormat[] __asm__("s_09a024c8");
extern const char topRightFormat[] __asm__("s_09a024e8");
extern const char topLeftFormat[] __asm__("s_09a02504");
extern const char drawMissing[] __asm__("s_09a02520");
extern const char drawMissing2[] __asm__("s_09a02570");
extern const char anchorFormat[] __asm__("s_09a02548");

void CGFaceRenderer::drawScreenFace(const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX, float anchorY,
                                    float alpha)
{
    CHBTrace trace(&traceDrawScreenFace);
    trace.info(worldFormat, position.x(), position.y(), position.z(), anchorX, anchorY, height, m_pixelScale);
    SGWindowPosition window = windowPosition(SGFacePosition(position.x(), position.y(), position.z() + height * m_pixelScale));
    float depthScale = m_referenceDepth / window.m_values[3];
    trace.info(depthScaleFormat, depthScale, m_referenceDepth);
    trace.info(windowFormat, window.m_values[0], window.m_values[1], window.m_values[2], window.m_values[3]);
    SGFaceBounds bounds(window.m_values[0] + anchorX * depthScale, window.m_values[0] + (texture.width() + anchorX) * depthScale,
                        window.m_values[1] + (texture.height() + anchorY) * depthScale, window.m_values[1] + anchorY * depthScale);
    if (isHidden(bounds, window))
        return;
    SGFacePosition bottomLeft(bounds.m_edges[SGFaceBounds::Left], bounds.m_edges[SGFaceBounds::Bottom], window.m_values[2]);
    trace.info(bottomLeftFormat, bottomLeft.m_x, 480 - bottomLeft.m_y, bottomLeft.m_z);
    SGFacePosition bottomRight(bounds.m_edges[SGFaceBounds::Right], bounds.m_edges[SGFaceBounds::Bottom], window.m_values[2]);
    trace.info(bottomRightFormat, bottomRight.m_x, 480 - bottomRight.m_y, bottomRight.m_z);
    SGFacePosition topRight(bounds.m_edges[SGFaceBounds::Right], bounds.m_edges[SGFaceBounds::Top], window.m_values[2]);
    trace.info(topRightFormat, topRight.m_x, 480 - topRight.m_y, topRight.m_z);
    SGFacePosition topLeft(bounds.m_edges[SGFaceBounds::Left], bounds.m_edges[SGFaceBounds::Top], window.m_values[2]);
    trace.info(topLeftFormat, topLeft.m_x, 480 - topLeft.m_y, topLeft.m_z);
    SGFaceColor color(1, 1, 1, alpha);
    SGFaceVertex *vertices = addScreenFace();
    if (!vertices)
        return;
    setFaceVertices(vertices, texture, bottomLeft, bottomRight, topRight, topLeft, color, m_verticesPerFace == VerticesPerTriangleFace);
}

void CGTexturedFace::drawOn(CGFaceRenderer *renderer) const
{
    CHBTrace trace(&traceDrawOn);
    renderer->m_boundTexture = m_texture->texture();
    SGFacePosition position = m_position;
    if (m_isKept && m_distance > 0 && renderer->squareDistanceTo(position) > renderer->m_radius * renderer->m_radius) {
        SGFacePosition ray = position - renderer->m_eye;
        SGFaceVector offset(renderer->m_eye.x() - renderer->m_center.x(), renderer->m_eye.y() - renderer->m_center.y());
        float square = ray.x() * ray.x() + ray.y() * ray.y();
        float p = 2 * (offset.x() * ray.x() + offset.y() * ray.y()) / square;
        float q = (offset.x() * offset.x() + offset.y() * offset.y() - renderer->m_radius * renderer->m_radius) / square;
        float root = sqrtf(p * p * 0.25f - q);
        position = renderer->m_eye + ray * (p * -0.5f + root);
    }
    if (m_alpha <= 0.01f && !m_isKept)
        return;
    float alpha = m_alpha;
    if (m_isKept)
        alpha = 1;
    if (m_background) {
        switch (m_backgroundKind) {
        case 0:
            renderer->drawScreenFace(*m_background, position, 0, -m_background->width() * 0.5f, 0, alpha);
            break;
        case 1:
            renderer->drawFace(*m_background, position, height(), -m_background->width() * 0.5f, -m_background->height() * 0.5f, alpha);
            break;
        case 2:
            trace.error(drawMissing);
            break;
        }
    }
    switch (m_kind) {
    case 0:
        if (m_hasShadow && m_alpha > 0.01f) {
            float anchorY = m_anchorY * renderer->m_yawPitchCosSin;
            renderer->drawShadow(*m_texture, position, m_height, m_anchorX, anchorY, alpha);
        }
        renderer->drawScreenFace(*m_texture, position, m_height, m_anchorX, m_anchorY * renderer->m_yawPitchCosSin, alpha);
        if (trace.isEnabled(8) && !m_background)
            trace.info(anchorFormat, m_anchorY, renderer->yawPitchCosSin());
        break;
    case 1:
        renderer->drawFace(*m_texture, position, height(), -m_texture->width() * 0.5f, -m_texture->height() * 0.5f, alpha);
        break;
    case 2:
        trace.error(drawMissing2);
        break;
    }
}
