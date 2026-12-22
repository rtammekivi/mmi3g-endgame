/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SG2DOffset {
    SG2DOffset(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct SG2DMatrix {
    double m_values[6];
};

class CG2DViewTransform {
public:
    void addOffset(SG2DOffset &offset) __asm__("FUN_09312bb4");
    void removeOffset(SG2DOffset &offset) __asm__("FUN_09312c06");

private:
    char m_transform[828];
    SG2DMatrix m_view;
    char m_tiles[2664];
    SG2DMatrix m_origin;
};

void CG2DViewTransform::addOffset(SG2DOffset &offset)
{
    const SG2DMatrix &origin = m_origin;
    const SG2DMatrix &view = m_view;
    SG2DOffset moved((int)(view.m_values[2] - origin.m_values[2]), (int)(view.m_values[5] - origin.m_values[5]));
    offset.m_x += moved.m_x;
    offset.m_y += moved.m_y;
}

void CG2DViewTransform::removeOffset(SG2DOffset &offset)
{
    const SG2DMatrix &origin = m_origin;
    const SG2DMatrix &view = m_view;
    SG2DOffset moved((int)(view.m_values[2] - origin.m_values[2]), (int)(view.m_values[5] - origin.m_values[5]));
    offset.m_x -= moved.m_x;
    offset.m_y -= moved.m_y;
}
