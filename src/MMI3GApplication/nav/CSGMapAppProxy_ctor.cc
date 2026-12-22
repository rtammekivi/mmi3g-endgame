/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CSGMapAppProxyC1Eii=0x08dcb56c _ZTV14CSGMapAppProxy=0x09851938 _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZN18CGMapViewAttributeC1Ev=0x0811294c _ZN19CGMapScreenAreaListC1Ev=0x0810f788 _ZN11CGMapIdListC1Ev=0x0810f770 _ZN15CGMapViewCameraC1Ev=0x08d666bc _ZN19CGMapScaleAttributeC1Ev=0x081231d0 _ZN16CGMapScreenPointC1Ev=0x08d6633c _ZN19CGMapObjectFlagListC1Ev=0x08111bec _ZN18CGMapConfigurationC1Ev=0x08d67868 _ZN16CMapTypeZoomListC1Ev=0x08121258 _ZN18CGMapManeuverViewsC1Ev=0x08d67cc4 _ZN22CGMapCrossingAttributeC1Ev=0x08d672e4 _ZN19CGMapRouteAttributeC1Ev=0x08d314ec _ZN23CGMapSelectionAttributeC1Ev=0x081138a8 _ZN15CFlagLayoutListC1Ev=0x0816635c _ZN12CNavLocationC1Ev=0x08343ed8 _ZN20CGMapScrollAttributeC1Ev=0x08112374 _ZN10CJobIdListC1Ev=0x08073e7c */
class CHBClient {
public:
    CHBClient(int a, int b, int service, const int *info, void *versions, void *requests);
    virtual void onMessage();

private:
    int m_4[28];
};

struct SGMapPosition {
    SGMapPosition() : m_longitude(0), m_latitude(0) {}

    int m_longitude;
    int m_latitude;
};

class CGMapViewAttribute {
public:
    CGMapViewAttribute();

private:
    int m_0[5];
};

class CGMapScreenAreaList {
public:
    CGMapScreenAreaList();

private:
    int m_0[7];
};

class CGMapIdList {
public:
    CGMapIdList();

private:
    int m_0[4];
};

class CGMapViewCamera {
public:
    CGMapViewCamera();

private:
    int m_0[4];
};

class CGMapScaleAttribute {
public:
    CGMapScaleAttribute();

private:
    int m_0[7];
};

class CGMapScreenPoint {
public:
    CGMapScreenPoint();

private:
    int m_0[4];
};

class CGMapObjectFlagList {
public:
    CGMapObjectFlagList();

private:
    int m_0[5];
};

class CGMapConfiguration {
public:
    CGMapConfiguration();

private:
    int m_0[43];
};

class CMapTypeZoomList {
public:
    CMapTypeZoomList();

private:
    int m_0[5];
};

class CGMapManeuverViews {
public:
    CGMapManeuverViews();

private:
    int m_0[25];
};

class CGMapCrossingAttribute {
public:
    CGMapCrossingAttribute();

private:
    int m_0[5];
};

class CGMapRouteAttribute {
public:
    CGMapRouteAttribute();

private:
    int m_0[8];
};

class CGMapSelectionAttribute {
public:
    CGMapSelectionAttribute();

private:
    int m_0[13];
};

class CFlagLayoutList {
public:
    CFlagLayoutList();

private:
    int m_0[6];
};

class CNavLocation {
public:
    CNavLocation();

private:
    int m_0[8];
};

class CGMapScrollAttribute {
public:
    CGMapScrollAttribute();

private:
    int m_0[46];
};

class CJobIdList {
public:
    CJobIdList();

private:
    int m_0[7];
};

class CSGMapAppProxy : public CHBClient {
public:
    CSGMapAppProxy(int a, int b);
    virtual void onMessage();

private:
    CGMapViewAttribute m_view;
    CGMapScreenAreaList m_screenAreas;
    CGMapIdList m_visibleIds;
    CGMapIdList m_selectedIds;
    int m_196[3];
    CGMapViewCamera m_camera;
    CGMapScaleAttribute m_scale;
    SGMapPosition m_position;
    CGMapScreenPoint m_carPosition;
    CGMapObjectFlagList m_objectFlags;
    CGMapConfiguration m_configuration;
    CMapTypeZoomList m_zooms;
    CMapTypeZoomList m_defaultZooms;
    int m_508[1];
    CGMapManeuverViews m_maneuverViews;
    CGMapCrossingAttribute m_crossing;
    CGMapRouteAttribute m_route;
    CGMapSelectionAttribute m_selection;
    CFlagLayoutList m_flagLayouts;
    int m_versions[36];
    int m_requests[7];
    CNavLocation m_topLeft;
    CNavLocation m_bottomRight;
    CGMapScrollAttribute m_scroll;
    CJobIdList m_jobs;
};

const int *mapAppServiceInfo() __asm__("FUN_08dcb22c");

CSGMapAppProxy::CSGMapAppProxy(int a, int b) : CHBClient(a, b, 108, mapAppServiceInfo(), m_versions, m_requests), m_position()
{
}
