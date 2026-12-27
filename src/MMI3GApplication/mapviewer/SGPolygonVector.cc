/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct SGPolygonVector {
    SGPolygonVector(float x, float y) : m_x(x), m_y(y) {}
    SGPolygonVector(const SGPolygonVector &other) : m_x(other.m_x), m_y(other.m_y) {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

SGPolygonVector operator+(const SGPolygonVector &a, const SGPolygonVector &b) __asm__("FUN_08d0f2f0");

SGPolygonVector operator+(const SGPolygonVector &a, const SGPolygonVector &b)
{
    return SGPolygonVector(a.m_x + b.x(), a.m_y + b.y());
}
