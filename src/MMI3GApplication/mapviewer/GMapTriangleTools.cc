/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
#include "CGSceneryTileLists.h"

struct SMapVertex {
    CScreenPoint position() const { return CScreenPoint(m_x, m_y); }

    int m_x;
    int m_y;
    int m_z;
    unsigned short m_flags;
};

enum { PrimitiveMask = 7, Primitive_Fan = 1, Primitive_Strip = 2, Primitive_Triangles = 4 };
enum { MaximumDistance = 30000 };

extern const char s_triangleTools[] __asm__("s_099f6c80");

int orientation(const CScreenPoint &a, const CScreenPoint &b, const CScreenPoint &c) __asm__("FUN_092592d8");
int isInTriangle(const CScreenPoint *triangle, const CScreenPoint &point) __asm__("FUN_0925935c");
int isInTriangles(const SMapVertex *vertices, unsigned count, int x, int y) __asm__("FUN_092593e8");
int isOnLine(const CScreenPoint &from, const CScreenPoint &to, const CScreenPoint &point, int width) __asm__("FUN_09259530");
int isInWideTriangles(const SMapVertex *vertices, unsigned count, int x, int y, int width) __asm__("FUN_09259678");

static inline int arePositive(int a, int b)
{
    return a >= 0 && b >= 0;
}

static inline int areNegative(int a, int b)
{
    return a <= 0 && b <= 0;
}

static inline int isBeyond(int a, int b)
{
    return a <= -MaximumDistance || b >= MaximumDistance;
}

int orientation(const CScreenPoint &a, const CScreenPoint &b, const CScreenPoint &c)
{
    int toCX = c.m_x - a.m_x;
    int toBY = b.m_y - a.m_y;
    int toBX = b.m_x - a.m_x;
    int toCY = c.m_y - a.m_y;
    while ((toCX >= MaximumDistance || toCX <= -MaximumDistance || toBY >= MaximumDistance) != 0 || isBeyond(toBY, toBX) ||
           isBeyond(toBX, toCY) || toCY <= -MaximumDistance) {
        toCX >>= 2;
        toBY >>= 2;
        toBX >>= 2;
        toCY >>= 2;
    }
    return toCX * toBY - toBX * toCY;
}

int isInTriangle(const CScreenPoint *triangle, const CScreenPoint &point)
{
    int result = 0;
    if (triangle) {
        int first = orientation(triangle[0], triangle[1], point);
        int second = orientation(triangle[1], triangle[2], point);
        int third = orientation(triangle[2], triangle[0], point);
        if ((arePositive(first, second) && third >= 0) || (areNegative(first, second) && third <= 0))
            result = 1;
    }
    return result;
}

int isInTriangles(const SMapVertex *vertices, unsigned count, int x, int y)
{
    if (!((vertices && count > 2) != 0))
        return 0;
    int result = 0;
    int primitive = 0;
    CScreenPoint triangle[3] = {CScreenPoint(0, 0), CScreenPoint(0, 0), CScreenPoint(0, 0)};
    CScreenPoint point(x, y);
    unsigned used = 0;
    while ((!result && used < count) != 0) {
        int start = vertices[used].m_flags & PrimitiveMask;
        if (start) {
            primitive = start;
            triangle[0] = vertices[used].position();
            used++;
            triangle[1] = vertices[used].position();
            used++;
            triangle[2] = vertices[used].position();
            used++;
        } else {
            switch (primitive) {
            case Primitive_Fan:
                triangle[1] = triangle[2];
                triangle[2] = vertices[used].position();
                used++;
                break;
            case Primitive_Strip:
                triangle[0] = triangle[1];
                triangle[1] = triangle[2];
                triangle[2] = vertices[used].position();
                used++;
                break;
            case Primitive_Triangles:
                triangle[0] = vertices[used].position();
                used++;
                triangle[1] = vertices[used].position();
                used++;
                triangle[2] = vertices[used].position();
                used++;
                break;
            default:
                hbAssertFailed(206, s_triangleTools);
                break;
            }
        }
        result = isInTriangle(triangle, point);
    }
    return result;
}

int isInWideTriangles(const SMapVertex *vertices, unsigned count, int x, int y, int width)
{
    if (!((vertices && count > 2) != 0))
        return 0;
    int result = 0;
    int primitive = 0;
    CScreenPoint triangle[3] = {CScreenPoint(0, 0), CScreenPoint(0, 0), CScreenPoint(0, 0)};
    CScreenPoint point(x, y);
    unsigned used = 0;
    while ((!result && used < count) != 0) {
        int start = vertices[used].m_flags & PrimitiveMask;
        if (start) {
            primitive = start;
            triangle[0] = vertices[used].position();
            used++;
            triangle[1] = vertices[used].position();
            used++;
            triangle[2] = vertices[used].position();
            used++;
        } else {
            switch (primitive) {
            case Primitive_Fan:
                triangle[1] = triangle[2];
                triangle[2] = vertices[used].position();
                used++;
                break;
            case Primitive_Strip:
                triangle[0] = triangle[1];
                triangle[1] = triangle[2];
                triangle[2] = vertices[used].position();
                used++;
                break;
            case Primitive_Triangles:
                triangle[0] = vertices[used].position();
                used++;
                triangle[1] = vertices[used].position();
                used++;
                triangle[2] = vertices[used].position();
                used++;
                break;
            default:
                hbAssertFailed(285, s_triangleTools);
                break;
            }
        }
        result = isInTriangle(triangle, point);
        if (!result)
            result = isOnLine(triangle[0], triangle[1], point, width);
        if (!result)
            result = isOnLine(triangle[1], triangle[2], point, width);
        if (!result)
            result = isOnLine(triangle[2], triangle[0], point, width);
    }
    return result;
}
