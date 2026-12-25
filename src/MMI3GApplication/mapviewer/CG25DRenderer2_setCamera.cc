/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SG25DMatrixC1Ev=0x093c6644 _ZN11SG25DMatrixC1ERKS_=0x093c63b0 _ZN11SG25DBoundsC1Ev=0x080cd118 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc __movstrSI12_i4=0x0804d180 tanf=0x0804c5b0 ceilf=0x0804c594 sqrtf=0x08049788 */
#include "CG25DRenderer2.h"
#include "CGFaceRenderer.h"
#include "CHBTrace.h"

extern "C" float tanf(float angle);
extern "C" float ceilf(float value);
extern "C" float sqrtf(float value);

extern const CHBTraceInfo traceSetCamera __asm__("d_09d8a1ec");
extern const char textHorizon[] __asm__("s_09a0c0a4");
extern int tileRendererFlags __asm__("d_09a5f684");

enum { FlatView = 2, FarView = 4 };
enum { CornerCount = 4 };

struct SG25DTransform {
    SG25DTransform inverse() const __asm__("FUN_092b2498");
    SG25DPoint operator*(const SG25DPoint &corner) const __asm__("FUN_092e0da0");

    double m_values[2][3];
};

class SG25DBounds {
public:
    SG25DBounds();
    void extend(const SG25DPoint &corner) __asm__("FUN_080cd5ec");
    const SG25DPoint &position() const { return m_minimum; }
    SG25DPoint size() const __asm__("FUN_092e3c3c");

private:
    SG25DPoint m_minimum;
    SG25DPoint m_maximum;
};

static inline SG25DMatrix translation(const SGFacePosition &offset)
{
    SG25DMatrix matrix;
    matrix.setTranslation(offset);
    return matrix;
}

static inline float projectHeight(const SG25DMatrix &matrix, float y)
{
    return (matrix.at(5) * y + matrix.at(13)) / (matrix.at(7) * y + matrix.at(15));
}

void CG25DRenderer2::setCamera(const CGGlobeCamera &camera)
{
    CHBTrace trace(&traceSetCamera);
    m_camera = camera;
    m_painter->setCamera(m_camera);
    m_pitch = camera.distance();
    float width = m_surfaceArea.size().width();
    float height = m_surfaceArea.size().height();
    float offsetX = m_camera.offset().x() - width * 0.5f;
    float offsetY = m_camera.offset().y() - height * 0.5f;
    float centerX = offsetX / (width * 0.5f);
    float centerY = offsetY / (height * 0.5f);
    float slope = tanf(m_camera.angle() / 360.0f * 3.1415927f);
    float aspect = width / height * slope;
    m_viewDistance = width * 0.5f / aspect;
    float far = m_camera.farPlane();
    far += m_viewDistance;
    float tilt = m_pitch / 180.0f * 3.1415927f;
    SG25DMatrix rotation;
    rotation.setRotationX(tilt);
    SGFacePosition position(0, 0, m_viewDistance);
    int isFlat = (tileRendererFlags & FlatView) > 0;
    float factor = (tileRendererFlags & FarView) > 0 ? 5.5f : 1.0f;
    float near = m_camera.nearPlane();
    if (m_painter->m_hasTextures) {
        m_perspectiveMatrix.setFrustum(-aspect * (centerX + 1.0f) * near * factor, aspect * (1.0f - centerX) * near * factor,
            slope * (1.0f - centerY) * near * factor, -slope * (centerY + 1.0f) * near * factor, near * factor, far * factor);
        m_perspectiveMatrix = m_perspectiveMatrix * translation(-position * factor);
        m_perspectiveMatrix = isFlat ? m_perspectiveMatrix : m_perspectiveMatrix * rotation;
        m_projectionMatrix = m_perspectiveMatrix;
    } else {
        m_projectionMatrix = m_perspectiveMatrix;
        m_projectionMatrix.setFrustum(-aspect * near * factor, aspect * near * factor, slope * (1.0f - centerY) * near * factor,
            -slope * (centerY + 1.0f) * near * factor, near * factor, far * factor);
        m_projectionMatrix = m_projectionMatrix * translation(-position * factor);
        m_projectionMatrix = isFlat ? m_projectionMatrix : m_projectionMatrix * rotation;
        m_perspectiveMatrix.setFrustum(-aspect * (centerX + 1.0f) * near * factor, aspect * (1.0f - centerX) * near * factor,
            slope * (1.0f - centerY) * near * factor, -slope * (centerY + 1.0f) * near * factor, near * factor, far * factor);
        m_perspectiveMatrix = m_perspectiveMatrix * translation(-position * factor);
        m_perspectiveMatrix = isFlat ? m_perspectiveMatrix : m_perspectiveMatrix * rotation;
    }
    m_perspectiveMatrix = m_perspectiveMatrix * translation(SGFacePosition(width * -0.5f - offsetX, height * -0.5f - offsetY, 0));

    SGFacePosition eye = rotation * position;
    float upper = m_camera.offset().y() / m_viewDistance;
    float lower = (height - m_camera.offset().y()) / m_viewDistance;
    SGFacePosition lowerNormal = rotation * SGFacePosition(0, 1, -lower);
    SGFacePosition upperNormal = rotation * SGFacePosition(0, -1, -upper);
    float bottom = eye.y() + eye.z() * (lowerNormal.z() / lowerNormal.y());
    float top;
    if (upperNormal.y() * eye.y() + eye.z() * upperNormal.z() > (far - m_viewDistance) * upperNormal.y())
        top = eye.y() + eye.z() * (upperNormal.z() / upperNormal.y());
    else
        top = far - m_viewDistance;
    int farWidth = (int)ceilf((m_viewDistance + -top * eye.y() / m_viewDistance) * width / m_viewDistance);
    int nearWidth = (int)ceilf((m_viewDistance - bottom * eye.y() / m_viewDistance) * width / m_viewDistance);
    m_farHeight = (int)ceilf(eye.z() + upperNormal.y() / upperNormal.z() * (eye.y() - top));
    top -= offsetY;
    bottom -= offsetY;
    m_area.setHeight((int)ceilf(top - bottom));
    m_area.m_origin = CScreenPoint((int)((width - farWidth) * 0.5f * (centerX + 1.0f)), (int)(height * 0.5f - top));
    m_area.setWidth(farWidth);
    m_nearWidth = nearWidth;
    m_skyHeight = (int)((1.0 - projectHeight(m_perspectiveMatrix, height * 0.5f - top)) * height * 0.5);
    trace.info(textHorizon, m_skyHeight);
    m_eyeHeight = eye.z();

    int leftInset = (int)((m_area.size().width() - m_nearWidth) * 0.5f * (centerX + 1.0f));
    int rightInset = (int)((m_nearWidth - m_area.size().width()) * 0.5f * (1.0f - centerX));
    SG25DTransform inverse = reinterpret_cast<const SG25DTransform *>(camera.viewMatrix())->inverse();
    int areaRight = m_area.right();
    int areaTop = m_area.y();
    SG25DPoint corners[CornerCount] = {
        SG25DPoint(areaRight, areaTop),
        SG25DPoint(areaRight + rightInset, areaTop + m_area.size().height()),
        SG25DPoint(m_area.x() + leftInset, m_area.y() + m_area.size().height()),
        SG25DPoint(m_area.x(), m_area.y())
    };
    for (unsigned i = 0; i < CornerCount; i++) {
        corners[i] = inverse * corners[i];
        m_corners[i] = corners[i];
    }

    int horizon = (int)top;
    float scale = m_styles ? m_styles->m_style->m_horizonScale : 0.0f;
    if (far * scale > m_viewDistance) {
        float distance = m_viewDistance / scale;
        float limit = distance * distance > eye.z() * eye.z() ? sqrtf(distance * distance - eye.z() * eye.z()) + eye.y() : 0.0f;
        if (limit < top)
            horizon = limit > (int)bottom ? (int)limit : (int)bottom;
    }
    m_horizon = (int)((1.0f - projectHeight(m_perspectiveMatrix, height * 0.5f - horizon)) * height * 0.5f);
    int horizonY = (int)top - horizon + m_area.y();
    int horizonWidth = (int)ceilf(width * (m_viewDistance - horizon * eye.y() / m_viewDistance) / m_viewDistance);
    float horizonLeft = m_area.x() + (m_area.size().width() - horizonWidth) * 0.5f * (centerX + 1.0f);
    float horizonRight = m_area.right() + (horizonWidth - m_area.size().width()) * 0.5f * (1.0f - centerX);
    SG25DPoint horizonCorners[CornerCount] = {
        SG25DPoint(horizonLeft, horizonY),
        SG25DPoint(horizonRight, horizonY)
    };
    SG25DBounds bounds;
    bounds.extend(corners[1]);
    bounds.extend(corners[2]);
    for (unsigned i = 0; i < CornerCount; i++) {
        horizonCorners[i] = inverse * horizonCorners[i];
        bounds.extend(horizonCorners[i]);
    }
    CScreenRect area(CScreenPoint((int)bounds.position().x(), (int)bounds.position().y()),
        CScreenSize((int)bounds.size().x(), (int)bounds.size().y()));
    m_highlight.extendTo(area);
    m_highlight.setCamera(m_camera.viewMatrix(), m_perspectiveMatrix, m_surfaceArea.size());
    for (int i = 0; i < m_groups.count(); i++) {
        CG2DGroupList &groups = m_groups[i].m_value;
        for (int j = 0; j < groups.count(); j++)
            groups[j]->intersect(m_area);
    }
    if (m_styles) {
        SGGlobePosition point = m_styles->m_position;
        m_camera.toMap(point);
        double depth = m_perspectiveMatrix.at(3) * point.m_x + m_perspectiveMatrix.at(7) * point.m_y + m_perspectiveMatrix.at(15);
        if (depth < 1.0)
            depth = 1.0;
        SGFacePosition projected = m_perspectiveMatrix * SGFacePosition(point.m_x, point.m_y, 0);
        projected = projected * (1.0 / depth);
        float halfWidth = m_buffer->size().width() * 0.5f;
        float halfHeight = m_buffer->size().height() * 0.5f;
        CScreenPoint &center = m_viewCenter;
        center.m_x = (int)(projected.x() * halfWidth + halfWidth);
        center.m_y = (int)(-projected.y() * halfHeight + halfHeight);
    }
}
