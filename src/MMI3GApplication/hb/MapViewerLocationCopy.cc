/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11MapLocationC1ERKS_=0x0856a454 _ZN12ViewLocationC1ERKS_=0x0905877c */

struct MapLocation {
    MapLocation(const MapLocation &other);

    int m_0[26];
};

struct ViewLocation {
    ViewLocation(const ViewLocation &other);

    MapLocation m_location;
    short m_rotation;
    int m_view;
};

ViewLocation::ViewLocation(const ViewLocation &other)
    : m_location(other.m_location), m_rotation(other.m_rotation), m_view(other.m_view)
{
}
