/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: atexit=0x0804bfac __sdivsi3_i4=0x08048e3c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CRouteStyleListC1Ev=0x08110bac _ZN15CRouteStyleListD1Ev=0x08111b44 _ZN11CRouteStyleC1Ev=0x08d669cc _ZN7SGPointC1Eii=0x08d66366 _ZN7SGPointC1ERKS_=0x0856026a _ZZN11MapPresCtrl14requestSetModeERKiE16savedCarPosition=0x09ce073c _ZGVZN11MapPresCtrl14requestSetModeERKiE16savedCarPosition=0x09ce0734 __tcf_0=0x0856108c */
#include "MapPresCtrl.h"

extern const CHBTraceInfo traceSetMode __asm__("d_09ce06b0");
extern const char sLeavingAlternativeRouteMap[] __asm__("s_0955fa7c");
extern const char sLeavingMapMode[] __asm__("s_0955fac4");
extern const char sRestoreCarPosition[] __asm__("s_0955fb08");
extern const char sDefaultCarPosition[] __asm__("s_0955fb3c");
extern const char sMiddleCarPosition[] __asm__("s_0955fb78");
extern const char sRouteMap[] __asm__("s_0955fbb0");
extern const char sPositionMap[] __asm__("s_0955fbd8");
extern const char sFreeMap[] __asm__("s_0955fc04");
extern const char sCrosshairMap[] __asm__("s_0955fc2c");
extern const char sPOIMap[] __asm__("s_0955fc58");
extern const char sRouteScrollMap[] __asm__("s_0955fc7c");
extern const char sAlternativeRouteMap[] __asm__("s_0955fca8");
extern const char sRouteBrowserMap[] __asm__("s_0955fcdc");
extern const char sDestinationMap[] __asm__("s_0955fd0c");
extern const char sInvalidMode[] __asm__("s_0955fd38");
extern const char sUpdateMapMode[] __asm__("s_0955de38");

enum MapMode {
    RouteMap,
    PositionMap,
    FreeMap,
    CrosshairMap,
    PoiMap,
    RouteScrollMap,
    AlternativeRouteMap,
    RouteBrowserMap = 8,
    DestinationMap
};

class CSavedCarPosition {
public:
    CSavedCarPosition() : m_x(0), m_y(0) {}
    ~CSavedCarPosition() {}

    void setX(int x) { m_x = x; }
    void setY(int y) { m_y = y; }

    int m_x;
    int m_y;
};

inline int isStatusValid(int status)
{
    return status == 2;
}

inline int isRouteMode(int mode)
{
    return mode == AlternativeRouteMap || mode == RouteMap;
}

inline int isPositionMode(int mode)
{
    return mode != AlternativeRouteMap && mode != RouteMap;
}

void MapPresCtrl::requestSetMode(const int &mode)
{
    CHBTrace trace(&traceSetMode);
    static CSavedCarPosition savedCarPosition;
    if (mode != m_mode) {
        switch (m_mode) {
        case AlternativeRouteMap: {
            trace.info(sLeavingAlternativeRouteMap);
            CRouteStyleList styles;
            CRouteStyle style;
            style.m_type = 4;
            style.m_visible = 0;
            style.m_zoomable = 1;
            styles.append(style);
            setRouteStyles(styles, 0, 0);
            break;
        }
        case RouteBrowserMap:
            m_browser.clear();
            break;
        case RouteMap:
        case 7:
            break;
        default:
            trace.info(sLeavingMapMode, m_mode);
        }
        if (isRouteMode(m_mode) || m_mode == RouteBrowserMap) {
            if (savedCarPosition.m_x > 0 && savedCarPosition.m_y > 0) {
                trace.warning(sRestoreCarPosition, savedCarPosition.m_x, savedCarPosition.m_y);
                setCarPosition(savedCarPosition.m_x, savedCarPosition.m_y);
            } else {
                trace.warning(sDefaultCarPosition);
                setCarPosition(50, 66);
            }
        }
    }
    if (isPositionMode(m_mode) && m_mode != RouteBrowserMap && m_carPositionState == 2) {
        SGPoint carPosition(m_carPosition);
        savedCarPosition.setX(carPosition.m_x * 100 / m_screenWidth);
        savedCarPosition.setY(carPosition.m_y * 100 / m_screenHeight);
    }
    switch (mode) {
    case RouteMap:
    case AlternativeRouteMap:
    case RouteBrowserMap:
        trace.warning(sMiddleCarPosition);
        setCarPosition(50, 50);
    }
    m_mode = mode;
    updateDestinationFlags();
    int isModeChanged = 0;
    int isRouteChanged = 0;
    if (isRouteMode(m_mode) || m_mode == RouteBrowserMap)
        setCenter(SGPoint(m_screenWidth / 2, m_screenHeight / 2));
    else
        setCenter(SGPoint(m_viewPort.m_width / 2 + m_viewPort.m_x, m_viewPort.m_height / 2 + m_viewPort.m_y));
    int mapMode;
    int status;
    switch (mode) {
    case RouteMap:
        if (trace.isEnabled(64))
            trace.debug(sRouteMap);
        isRouteChanged = 1;
        mapMode = getMapMode(status);
        if (mapMode != RouteMap || !isStatusValid(status))
            setMapMode(0);
        else
            isModeChanged = 1;
        break;
    case PositionMap: {
        if (trace.isEnabled(64))
            trace.debug(sPositionMap);
        setMapMode(1);
        CRouteStyleList styles;
        CRouteStyle style;
        style.m_type = 2;
        style.m_visible = 1;
        styles.append(style);
        setRouteStyles(styles, 0, 0);
        break;
    }
    case FreeMap:
        if (trace.isEnabled(64))
            trace.debug(sFreeMap);
        setMapMode(2);
        break;
    case CrosshairMap:
        if (trace.isEnabled(64))
            trace.debug(sCrosshairMap);
        setMapMode(3);
        break;
    case PoiMap:
        if (trace.isEnabled(64))
            trace.debug(sPOIMap);
        setMapMode(4);
        break;
    case RouteScrollMap:
        if (trace.isEnabled(64))
            trace.debug(sRouteScrollMap);
        setMapMode(5);
        break;
    case AlternativeRouteMap:
        if (trace.isEnabled(64))
            trace.debug(sAlternativeRouteMap);
        mapMode = getMapMode(status);
        if (mapMode != RouteMap || !isStatusValid(status))
            setMapMode(0);
        highlightRoute();
        m_activeRoute = -1;
        break;
    case RouteBrowserMap: {
        if (trace.isEnabled(64))
            trace.debug(sRouteBrowserMap);
        mapMode = getMapMode(status);
        if (mapMode != RouteMap || !isStatusValid(status))
            setMapMode(0);
        m_browser.start();
        CRouteStyleList styles;
        CRouteStyle style;
        style.m_type = 1;
        style.m_visible = 1;
        styles.append(style);
        setRouteStyles(styles, 1, 1);
        break;
    }
    case DestinationMap:
        trace.info(sDestinationMap);
        setMapMode(2);
        requestSetLocation(2, m_locations.waypointCount());
        break;
    case 7:
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sInvalidMode);
    }
    if (isRouteChanged) {
        updateRouteStyles();
        if (isModeChanged) {
            trace.info(sUpdateMapMode, m_mode);
            updateMapMode(m_mode);
        }
    }
    updateStatus();
}
