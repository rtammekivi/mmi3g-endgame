/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct TGeometryPoint {
    TGeometryPoint(int x, int y) : m_x(x), m_y(y) {}
    TGeometryPoint(const TGeometryPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

TGeometryPoint operator-(const TGeometryPoint &a, const TGeometryPoint &b) __asm__("FUN_08d0ba98");

TGeometryPoint operator-(const TGeometryPoint &a, const TGeometryPoint &b)
{
    return TGeometryPoint(a.m_x - b.x(), a.m_y - b.y());
}
