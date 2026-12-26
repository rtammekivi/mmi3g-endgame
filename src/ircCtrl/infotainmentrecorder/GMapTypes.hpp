#ifndef GMAPTYPES_HPP
#define GMAPTYPES_HPP

namespace GMap
{
enum EGMapMode
{
    RouteMap = 0,
    PositionMap = 1,
    FreeMap = 2,
    CrosshairMap = 3,
    POIMap = 4,
    RouteScrollMap = 5
};

enum EGMapOrientation
{
    HeadingUp = 0,
    TargetUp = 1,
    NorthUp = 2,
    PointUp = 3,
    NorthUpEllipsis = 4
};

enum EMapDayNight
{
    MAP_NIGHT = 0,
    MAP_DAY = 1,
    MAP_TMCMAP = 2,
    MAP_LAST_DAY_NIGHT = 3
};
}

#endif
