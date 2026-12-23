/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10SGGRExtentC1Ev=0x092d3674 */
struct SGGRCorner {
    SGGRCorner() {}
    SGGRCorner(int x, int y) : m_x(x), m_y(y) {}
    SGGRCorner &operator=(const SGGRCorner &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct SGGRExtent {
    SGGRExtent();

    SGGRCorner m_from;
    SGGRCorner m_to;
};

extern const int largestInt __asm__("d_098336f0");
extern const int smallestInt __asm__("d_098336f4");

SGGRExtent::SGGRExtent() : m_from(largestInt, largestInt)
{
    m_to = SGGRCorner(smallestInt, smallestInt);
}
