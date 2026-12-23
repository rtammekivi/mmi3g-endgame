/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CISPosXYC1ERKS_=0x08ee9834 _FSin=0x0804a10c _FSqrt=0x08049788 _FAtan=0x0804c984 __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern "C" float _FSin(float angle, unsigned quadrant);
extern "C" float _FSqrt(float value);
extern "C" float _FAtan(float value);

inline float sine(float angle) { return _FSin(angle, 0); }
inline float cosine(float angle) { return _FSin(angle, 1); }

static const float Radius = 6378137.0f;
static const float Radian = 0.017453292f;
static const float Degree = 57.295776f;
static const float Pi = 3.1415927f;

void CISPosXY::move(float x, float y)
{
    m_y += x * Degree * (1.0f / Radius) / cosine(getX() * Radian);
    m_x += y * Degree * (1.0f / Radius);
}

void CISPosXY::moveAlong(float angle, float distance)
{
    angle *= Radian;
    float x = sine(angle) * distance;
    float y = distance * cosine(angle);
    move(x, y);
}

float getAngle(const CISPosXY &from, const CISPosXY &to)
{
    float y = to.getY() - from.getY();
    float x = to.getX() - from.getX();
    if (y == 0.0f && x == 0.0f)
        return 0.0f;
    if (x == 0.0f)
        return y > 0.0f ? 90.0f : 270.0f;
    if (y == 0.0f)
        return x > 0.0f ? 0.0f : 180.0f;
    float scale = cosine((from.getX() + to.getX()) * Radian * 0.5f);
    float angle = _FAtan(y / x * scale);
    if (x < 0.0f) {
        if (y < 0.0f)
            angle -= Pi;
        else
            angle += Pi;
    }
    if (angle < 0.0f)
        angle += 2.0f * Pi;
    return angle / Pi * 180.0f;
}

void getDelta(const CISPosXY &from, const CISPosXY &to, float &x, float &y)
{
    float deltaY = (to.getY() - from.getY()) * Radian;
    float deltaX = (to.getX() - from.getX()) * Radian;
    float scale = cosine((from.getX() + to.getX()) * Radian * 0.5f);
    x = deltaY * Radius * scale;
    y = deltaX * Radius;
}

float getDistance(const CISPosXY &from, const CISPosXY &to)
{
    float x;
    float y;
    getDelta(from, to, x, y);
    return _FSqrt(x * x + y * y);
}

CISPosXY::CISPosXY(const CISPosXY &other)
{
    m_x = other.getX();
    m_y = other.getY();
}
