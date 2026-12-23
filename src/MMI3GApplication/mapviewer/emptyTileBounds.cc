/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct CGTilePoint {
    CGTilePoint() {}
    CGTilePoint(int x, int y) : m_x(x), m_y(y) {}

    int m_x;
    int m_y;
};

struct CGTileBounds {
    CGTileBounds()
    {
        m_from = CGTilePoint(0, 0);
        m_to = CGTilePoint(0, 0);
    }

    CGTilePoint m_from;
    CGTilePoint m_to;
};

CGTileBounds emptyBounds() __asm__("FUN_09262fb8");
CGTileBounds emptyBounds()
{
    return CGTileBounds();
}
