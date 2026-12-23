/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _ZN16CGMapVisibleTileC1Ev=0x08d35fc8 _ZN19CGMapSegmentRequestC1ERK18CGMapSegmentTileIdiii=0x08d3c758 _Znwj=0x0807e738 _ZN14CGMapAnimationC1Eiiii=0x0935da30 */

struct CGMapVisibleTile {
    CGMapVisibleTile();

    int m_x;
    int m_y;
    float m_scale;
};

CGMapVisibleTile::CGMapVisibleTile() : m_x(0), m_y(0), m_scale(0)
{
}

struct CGMapSegmentTileId {
    CGMapSegmentTileId(const CGMapSegmentTileId &other)
    {
        *this = other;
    }

    CGMapSegmentTileId &operator=(const CGMapSegmentTileId &other)
    {
        m_layer = other.m_layer;
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        m_offset = other.m_offset;
        return *this;
    }

    int m_x;
    int m_y;
    int m_level;
    int m_offset;
    signed char m_layer;
};

struct CGMapSegmentRequest {
    CGMapSegmentRequest(const CGMapSegmentTileId &tile, int id, int type, int state);

    CGMapSegmentTileId m_tile;
    int m_type;
    int m_id;
    int m_state;
};

CGMapSegmentRequest::CGMapSegmentRequest(const CGMapSegmentTileId &tile, int id, int type, int state)
    : m_tile(tile), m_type(type), m_id(id), m_state(state)
{
}

class CGMapAnimation {
public:
    CGMapAnimation(int view, int target, int duration, int mode);

private:
    int m_data[25];
};

class CGMapAnimationFactory {
public:
    CGMapAnimation *create(int view, int target, int duration, int mode) __asm__("FUN_08d333f0");
};

CGMapAnimation *CGMapAnimationFactory::create(int view, int target, int duration, int mode)
{
    return new CGMapAnimation(view, target, duration, mode);
}
