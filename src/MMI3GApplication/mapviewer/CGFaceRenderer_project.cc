/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 __movstrSI12_i4=0x0804d180 sqrtf=0x08049788 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CGFaceRenderer.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern "C" float sqrtf(float value);

extern const CHBTraceInfo traceWindowPosition __asm__("d_09d89040");
extern const CHBTraceInfo traceFaceProject __asm__("d_09d89064");
extern const CHBTraceInfo traceProject __asm__("d_09d89088");
extern const char texturedFaceFile[] __asm__("s_09a02390");
extern const char positionFormat[] __asm__("s_09a023c8");
extern const char homogeneousFormat[] __asm__("s_09a023e0");
extern const char windowFormat[] __asm__("s_09a02400");
extern const char windowDeltaFormat[] __asm__("s_09a02420");
extern const char worldFormat[] __asm__("s_09a02434");
extern const char referenceDepthFormat[] __asm__("s_09a0259c");
extern const char depthScaleFormat[] __asm__("s_09a025ac");
extern const char resultFormat[] __asm__("s_09a025d0");
extern const char facePositionFormat[] __asm__("s_09a025f0");
extern const char distanceFormat[] __asm__("s_09a0260c");
extern const char anchorFormat[] __asm__("s_09a02548");
extern const char projectMissing[] __asm__("s_09a02630");
extern const char projectMissing2[] __asm__("s_09a0265c");

inline float SGHomogeneousPosition::operator[](unsigned index) const
{
    if (index > 3)
        hbAssertFailed(331, texturedFaceFile);
    return m_values[index];
}

inline SGHomogeneousPosition &SGHomogeneousPosition::operator=(const SGHomogeneousPosition &other)
{
    if (&other != this)
        for (int i = 0; i < 4; i++)
            m_values[i] = other[i];
    return *this;
}

SGWindowPosition CGFaceRenderer::windowPosition(const SGFacePosition &position) const
{
    CHBTrace trace(&traceWindowPosition);
    trace.info(positionFormat, position.m_x, position.m_y, position.m_z);
    SGHomogeneousPosition projected;
    const SGHomogeneousPosition &result = m_projection * SGHomogeneousPosition(position.m_x, position.m_y, position.m_z);
    projected = result;
    trace.info(homogeneousFormat, projected.m_values[0], projected.m_values[1], projected.m_values[2], projected.m_values[3]);
    SGWindowPosition window((projected.m_values[0] / projected.m_values[3] + 1) * 0.5f * area().m_width + area().m_x,
                            (projected.m_values[1] / projected.m_values[3] + 1) * 0.5f * area().m_height + area().m_y,
                            projected.m_values[2] / projected.m_values[3], projected.m_values[3]);
    trace.info(windowFormat, window.x(), window.y(), window.z(), window.w());
    trace.info(windowDeltaFormat, 240 - window.y());
    return window;
}

int CGFaceRenderer::project(CGCornerPoints &points, const CGFaceTexture &texture, const SGFacePosition &position, float height, float anchorX,
                            float anchorY) const
{
    CHBTrace trace(&traceProject);
    trace.info(worldFormat, position.x(), position.y(), position.z(), anchorX, anchorY, height, m_pixelScale);
    SGWindowPosition window = windowPosition(SGFacePosition(position.x(), position.y(), position.z() + height * m_pixelScale));
    float depthScale = m_referenceDepth / window.m_values[3];
    trace.info(referenceDepthFormat, m_referenceDepth);
    trace.info(windowFormat, window.m_values[0], window.m_values[1], window.m_values[2], window.m_values[3]);
    trace.info(depthScaleFormat, depthScale, texture.width(), texture.height());
    SGFaceBounds bounds(window.m_values[0] + anchorX * depthScale, window.m_values[0] + (texture.width() + anchorX) * depthScale,
                        window.m_values[1] + (texture.height() + anchorY) * depthScale, window.m_values[1] + anchorY * depthScale);
    if (isHidden(bounds, window))
        return 0;
    points.resize(4, SGFacePosition(0, 0, 0));
    points[0] = SGFacePosition(bounds.m_edges[SGFaceBounds::Left], area().bottom() - bounds.m_edges[SGFaceBounds::Bottom], window.m_values[2]);
    points[1] = SGFacePosition(bounds.m_edges[SGFaceBounds::Right], area().bottom() - bounds.m_edges[SGFaceBounds::Bottom], window.m_values[2]);
    points[2] = SGFacePosition(bounds.m_edges[SGFaceBounds::Right], area().bottom() - bounds.m_edges[SGFaceBounds::Top], window.m_values[2]);
    points[3] = SGFacePosition(bounds.m_edges[SGFaceBounds::Left], area().bottom() - bounds.m_edges[SGFaceBounds::Top], window.m_values[2]);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < 4; i++)
            trace.info(resultFormat, i, points[i].m_x, points[i].m_y, points[i].m_z);
    }
    return 1;
}

int CGTexturedFace::project(CGCornerPoints &points, const CGFaceRenderer &renderer) const
{
    CHBTrace trace(&traceFaceProject);
    SGFacePosition position = m_position;
    trace.info(facePositionFormat, position.m_x, position.m_y, position.m_z);
    trace.info(distanceFormat, m_isKept, m_distance);
    if (m_isKept && m_distance > 0 && squareDistance(position, renderer.m_center) > renderer.m_radius * renderer.m_radius) {
        SGFacePosition ray = position - renderer.m_eye;
        SGFaceVector offset(renderer.m_eye.x() - renderer.m_center.x(), renderer.m_eye.y() - renderer.m_center.y());
        float square = ray.x() * ray.x() + ray.y() * ray.y();
        float p = 2 * (offset.x() * ray.x() + offset.y() * ray.y()) / square;
        float q = (offset.x() * offset.x() + offset.y() * offset.y() - renderer.m_radius * renderer.m_radius) / square;
        float root = sqrtf(p * p * 0.25f - q);
        position = renderer.m_eye + ray * (p * -0.5f + root);
    }
    if (m_alpha <= 0.01f && !m_isKept)
        return 0;
    switch (m_kind) {
    case 0:
        trace.info(anchorFormat, m_anchorY, renderer.yawPitchCosSin());
        return renderer.project(points, *m_texture, position, m_height, m_anchorX, m_anchorY * renderer.m_yawPitchCosSin);
    case 1:
        trace.error(projectMissing);
        break;
    case 2:
        trace.error(projectMissing2);
        break;
    }
    return 0;
}
