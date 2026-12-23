/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CGMapRectC1ERK14CGMapRectPointS2_=0x080bc2a0 _ZN9CGMapRectC1ERKS_=0x08121ba0 */
struct CGMapRectPoint {
    CGMapRectPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapRectPoint() {}
    int getX() const { return m_x; }
    int getY() const { return m_y; }
    int isEmpty() const { return !m_x || !m_y; }

    int m_x;
    int m_y;
};

class CGMapRect {
public:
    CGMapRect(const CGMapRectPoint &position, const CGMapRectPoint &size);
    CGMapRect(const CGMapRect &other);
    CGMapRect operator|(const CGMapRect &other) const __asm__("FUN_08d526e0");
    int isEmpty() const { return m_size.isEmpty(); }

private:
    CGMapRectPoint m_position;
    CGMapRectPoint m_size;
};

CGMapRect CGMapRect::operator|(const CGMapRect &other) const
{
    if (other.isEmpty())
        return *this;
    if (isEmpty())
        return other;
    int left = m_position.getX();
    int right = left + m_size.getX();
    int top = m_position.getY();
    int bottom = top + m_size.getY();
    if (left > other.m_position.getX())
        left = other.m_position.getX();
    if (right < other.m_position.getX() + other.m_size.getX())
        right = other.m_position.getX() + other.m_size.getX();
    if (top > other.m_position.getY())
        top = other.m_position.getY();
    if (bottom < other.m_position.getY() + other.m_size.getY())
        bottom = other.m_position.getY() + other.m_size.getY();
    return CGMapRect(CGMapRectPoint(left, top), CGMapRectPoint(right - left, bottom - top));
}
