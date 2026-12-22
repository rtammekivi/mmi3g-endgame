/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZmlRK8CGVectorf=0x08d0f2c0 _ZNK7CGImage4dataERPhS1_iRi=0x08d0f258 _ZplRK8CGVectorS1_=0x08d0f2f0 _FSin=0x0804a10c _ZNK7CGImage6rotateERK11CScreenRectRK12CScreenPointP8CGVectorf=0x08d0f324 */
#include "CGGRImage.h"

extern "C" float _FSin(float angle, int isCosine);

CGVector operator*(const CGVector &vector, float factor)
{
    return CGVector(vector.m_x * factor, vector.m_y * factor);
}

void CGImage::data(unsigned char *&pixels, unsigned char *&alpha, int type, int &isOwned) const
{
    if (m_source) {
        m_source->data(m_id, m_width, m_height, type, pixels, alpha, isOwned);
    } else {
        pixels = 0;
        alpha = 0;
        isOwned = 0;
    }
}

void CGImage::rotate(const CScreenRect &area, const CScreenPoint &centre, CGVector *corners, float angle) const
{
    if (!corners)
        return;
    float sine = 0;
    float cosine = 1;
    CGVector origin(area.x(), area.y());
    if (angle != 0) {
        float radians = angle / 180.0 * 3.14159265358979323846;
        cosine = _FSin(radians, 1);
        sine = _FSin(radians, 0);
    }
    CGVector xAxis(cosine, -sine);
    CGVector yAxis(sine, cosine);
    CGVector left = xAxis * -centre.x();
    CGVector right = xAxis * (area.size().width() - centre.x());
    CGVector top = yAxis * -centre.y();
    CGVector bottom = yAxis * (area.size().height() - centre.y());
    corners[0] = origin + left + top;
    corners[1] = origin + left + bottom;
    corners[2] = origin + right + bottom;
    corners[3] = origin + right + top;
}
