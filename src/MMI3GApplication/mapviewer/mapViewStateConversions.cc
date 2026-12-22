/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGMapGeoPositionC1Ev=0x08340410 _ZN16CGMapGeoPositionD1Ev=0x0834043a _ZN17CGMapViewSnapshotC1ERK17SGMapViewPosition=0x08d666ec */

struct SGMapPlanePoint {
    SGMapPlanePoint() {}

    int m_x;
    int m_y;
};

class CGMapGeoPosition {
public:
    CGMapGeoPosition();
    CGMapGeoPosition(const CGMapGeoPosition &position);
    ~CGMapGeoPosition();
    CGMapGeoPosition &operator=(const CGMapGeoPosition &position) __asm__("FUN_08340678");

private:
    int m_longitude;
    int m_latitude;
};

struct SGMapViewPosition {
    char m_point[24];
    short m_heading;
    float m_scale;
};

class CGMapViewSnapshot {
public:
    CGMapViewSnapshot(const SGMapViewPosition &position);

private:
    CGMapGeoPosition m_position;
    short m_heading;
    float m_scale;
};

void projectPosition(SGMapPlanePoint *point, const SGMapViewPosition &position) __asm__("FUN_08d6654c");
CGMapGeoPosition toGeoPosition(const SGMapPlanePoint *point) __asm__("FUN_08d665bc");

CGMapViewSnapshot::CGMapViewSnapshot(const SGMapViewPosition &position)
    : m_heading(position.m_heading), m_scale(position.m_scale)
{
    SGMapPlanePoint point;
    SGMapPlanePoint &plane = point;
    projectPosition(&plane, position);
    m_position = toGeoPosition(&plane);
}
