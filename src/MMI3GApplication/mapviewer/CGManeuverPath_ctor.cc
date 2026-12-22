/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CGMapAreaC1ERK10CGMapPointS2_=0x080bc2a0 _ZN9CGMapAreaC1ERKS_=0x08121ba0 _ZN14CGManeuverPathC1Ev=0x08d5641c */
struct CGMapPoint {
    CGMapPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapPoint() {}

    int m_x;
    int m_y;
};

struct CGMapArea {
    CGMapArea(const CGMapPoint &position, const CGMapPoint &size);
    CGMapArea(const CGMapArea &other);

    CGMapPoint m_position;
    CGMapPoint m_size;
};

class CGManeuverPath {
public:
    CGManeuverPath();

private:
    enum { NoManeuver = 0xffff };

    CGMapArea m_scale;
    CGMapArea m_actualScale;
    CGMapArea m_window;
    CGMapArea m_windowScale;
    CGMapArea m_actualWindow;
    CGMapPoint m_center;
    CGMapArea m_bounds;
    CGMapArea m_streetBounds;
    float m_lineWidth;
    unsigned short m_7c;
    unsigned short m_7e;
    unsigned short m_80;
    unsigned short m_82;
    unsigned short m_84;
    int m_88;
    unsigned short m_8c;
    unsigned char m_8e;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_a4;
    int m_a8;
    unsigned short m_maneuver;
    int m_pitch;
};

CGManeuverPath::CGManeuverPath()
    : m_scale(CGMapPoint(0, 0), CGMapPoint(1, 1)), m_actualScale(m_scale), m_window(CGMapPoint(0, 0), CGMapPoint(277, 124)),
      m_windowScale(CGMapPoint(0, 0), CGMapPoint(1, 1)), m_actualWindow(m_window), m_center(138, 62),
      m_bounds(CGMapPoint(0, 0), CGMapPoint(0, 0)), m_streetBounds(CGMapPoint(0, 0), CGMapPoint(0, 0)), m_lineWidth(0.7f), m_7c(50),
      m_7e(0), m_80(0), m_82(10), m_84(15), m_88(0), m_8c(0), m_8e(0), m_90(1), m_94(0), m_98(100), m_9c(0), m_a0(1), m_a4(0),
      m_a8(0), m_maneuver(NoManeuver), m_pitch(-45)
{
}
