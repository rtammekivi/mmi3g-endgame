/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN18CGProjectionMatrixC1Ev=0x093c6644 */
#include "CGMapProjection.h"

float tangentFloat(float angle) __asm__("FUN_0804c5b0");

class CGProjectionMatrix {
public:
    CGProjectionMatrix();
    void setRotationX(float angle) __asm__("FUN_093c65bc");
    CGProjectionVector operator*(const CGProjectionVector &vector) const __asm__("FUN_093c69d4");

private:
    float m_values[4][4];
};

void CGMapProjection::toMap(CGProjectionPoint &point, int isFlat) const
{
    if (isFlat) {
        m_inverse.apply(point);
        return;
    }
    float width = m_viewport.width();
    float height = m_viewport.height();
    float carX = m_carOffset.x();
    float carY = m_carOffset.y();
    float x = point.x() - carX;
    float y = point.y() - carY;
    double halfAngle = fovy() / 360.0f;
    double pi = Pi;
    float slope = tangentFloat(halfAngle * pi);
    float aspect = width / height;
    float focalLength = 0.5f * width / (aspect * slope);
    float total = distance() + focalLength;
    float rotation = pitch() / -180.0f * pi;
    CGProjectionMatrix matrix;
    matrix.setRotationX(rotation);
    CGProjectionVector position = matrix * CGProjectionVector(0.0f, 0.0f, focalLength);
    CGProjectionVector direction = matrix * CGProjectionVector(x, y, -focalLength);
    float factor;
    if (position.z() * focalLength < -direction.z() * total)
        factor = -position.z() / direction.z();
    else
        factor = total / focalLength;
    point.m_x = position.x() + direction.x() * factor + carX;
    point.m_y = position.y() + factor * direction.y() + carY;
    toMap(point);
}
