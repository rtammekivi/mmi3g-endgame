/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN10CG3DMatrixC1Ev=0x093c6644 _ZN20CGProjectionViewportC1ERK20CGProjectionPositionRK16CGProjectionSize=0x080bc2a0 */
#include "CGMapProjection.h"
#include "CG3DMatrix.h"
#include "CGPolygonClipper.h"

float tangentFloat(float angle) __asm__("FUN_0804c5b0");
float roundUp(float value) __asm__("FUN_0804c594");

struct CGProjectionCorner : CGProjectionPoint {
    CGProjectionCorner(double x, double y) : CGProjectionPoint(x, y) {}
    CGProjectionCorner(const CGProjectionCorner &other) : CGProjectionPoint(other) {}
    ~CGProjectionCorner() {}
    CGProjectionCorner &operator=(const CGProjectionPoint &other)
    {
        CGProjectionPoint::operator=(other);
        return *this;
    }
};

static inline CG3DMatrix translationOf(const CG3DVector3D &offset)
{
    CG3DMatrix translation;
    translation.setTranslation(offset);
    return translation;
}

void CGMapProjection::visibleCorners(SGPolygonVector *corners, int isFlat) const
{
    float width = m_viewport.width();
    float height = m_viewport.height();
    float slope = tangentFloat(fovy() / 360.0f * 3.1415927f);
    float aspect = width / height * slope;
    float halfWidth = 0.5f * width;
    float focalLength = halfWidth / aspect;
    float total = distance() + focalLength;
    float angle = 0;
    if (!isFlat)
        angle = pitch() / 180.0f * 3.1415927f;
    CG3DMatrix rotation;
    rotation.setRotationX(angle);
    CG3DVector3D position(0, 0, focalLength);
    float left = m_carOffset.x() - halfWidth;
    float top = m_carOffset.y() - height * 0.5f;
    float x = left / halfWidth;
    float y = top / (height * 0.5f);
    CG3DMatrix projection;
    float nearLeft = -aspect * (x + 1.0f);
    float near = nearPlane();
    aspect *= 1.0f - x;
    float b = (1.0f - y) * slope;
    slope = -slope;
    y += 1.0f;
    y *= slope;
    projection.setFrustum(nearLeft * near, aspect * near, b * near, y * near, near, total);
    projection = projection * translationOf(-position);
    projection = projection * rotation;
    projection = projection * translationOf(CG3DVector3D(width * -0.5f - left, height * -0.5f - top, 0));
    CG3DVector3D eye = rotation * position;
    float above = m_carOffset.y() / focalLength;
    float below = (height - m_carOffset.y()) / focalLength;
    CG3DVector3D lowerNormal = rotation * CG3DVector3D(0, 1.0f, -below);
    CG3DVector3D upperNormal = rotation * CG3DVector3D(0, -1.0f, -above);
    float lower = eye.y() + eye.z() * (lowerNormal.z() / lowerNormal.y());
    float upper;
    if (isFlat || upperNormal.y() * eye.y() + upperNormal.z() * eye.z() > (total - focalLength) * upperNormal.y())
        upper = upperNormal.z() / upperNormal.y() * eye.z() + eye.y();
    else
        upper = total - focalLength;
    float shift = -upper * eye.y() / focalLength;
    int upperWidth = (int)roundUp(m_viewport.width() * (shift + focalLength) / focalLength);
    int lowerWidth = (int)roundUp(m_viewport.width() * (focalLength - lower * eye.y() / focalLength) / focalLength);
    upper -= top;
    lower -= top;
    CGProjectionViewport box(CGProjectionPosition((int)((width - upperWidth) * 0.5f * (x + 1.0f)), (int)(height * 0.5f - upper)), CGProjectionSize(upperWidth, (int)roundUp(upper - lower)));
    int leftInset = (int)((box.width() - lowerWidth) * 0.5f * (x + 1.0f));
    int rightInset = (int)((lowerWidth - box.width()) * 0.5f * (1.0f - x));
    CGProjectionCorner points[4] = { CGProjectionCorner(box.left() + box.width(), box.top()), CGProjectionCorner(box.left() + box.width() + rightInset, box.top() + box.height()),
                                     CGProjectionCorner(box.left() + leftInset, box.top() + box.height()), CGProjectionCorner(box.left(), box.top()) };
    CGMapTransform inverse = transform().inverse();
    for (int i = 0; i < 4; i++) {
        points[i] = inverse * points[i];
        float px = points[i].x();
        corners[i].m_x = px;
        float py = points[i].y();
        corners[i].m_y = py;
    }
}
