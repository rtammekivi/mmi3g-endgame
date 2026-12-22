/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN9CHBClientC2EiiiPKiPvS2_=0x080936c8 _ZTV19CGMap2DMessageProxy=0x098332e4 _ZN19CGMap2DMessageProxyC1Eii=0x08d2c364 _ZN14CGMap2DPoiListC1Ev=0x08d28dac _ZN16CGMap2DSelectionC1Ev=0x08d32a78 _ZN16CGMap2DRouteListC1Ev=0x08d28e28 _ZN13CGMap2DStatusC1Ev=0x081138a8 _ZN22CGMap2DRestrictionListC1Ev=0x08122f14 _ZN18CGMap2DCameraStateC1Ev=0x08d30aa4 _ZN11CGMap2DAreaC1Ev=0x08d31cb4 */
#include "CGMap2DMessage.h"

const int *map2DInterfaceInfo() __asm__("FUN_08d2c014");

class CHBClient {
public:
    CHBClient(int context, int receiver, int service, const int *info, void *attributeStates, void *requestStates);
    virtual ~CHBClient();

private:
    char m_reserved[96];
};

class CGMap2DMessageProxy : public CHBClient {
public:
    CGMap2DMessageProxy(int context, int receiver);
    virtual ~CGMap2DMessageProxy();

private:
    float m_scale;
    short m_rotation;
    int m_viewMode;
    int m_visibility;
    int m_zoomState;
    int m_windowZoomState;
    CGMap2DPosition m_center;
    CGMap2DPoiList m_pois;
    CGMap2DSelection m_selection;
    int m_selectedId;
    CGMap2DRouteList m_routes;
    CGMap2DStatus m_status;
    CGMap2DSelection m_highlighted;
    CGMap2DRestrictionList m_restrictions;
    int m_attributeStates[14];
    int m_requestStates[8];
    CGMap2DCameraState m_camera;
    CGMap2DSelection m_pressed;
    CGMap2DSelection m_released;
    CGMap2DPosition m_dragPosition;
    CGMap2DCameraState m_movedCamera;
    int m_requestState;
    int m_language;
    CGMap2DArea m_area;
};

CGMap2DMessageProxy::CGMap2DMessageProxy(int context, int receiver)
    : CHBClient(context, receiver, 101, map2DInterfaceInfo(), m_attributeStates, m_requestStates)
{
}
