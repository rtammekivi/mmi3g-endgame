/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGMap2DPoiListC1Ev=0x08d28dac _ZN16CGMap2DSelectionC1Ev=0x08d32a78 _ZN16CGMap2DRouteListC1Ev=0x08d28e28 _ZN13CGMap2DStatusC1Ev=0x081138a8 _ZN22CGMap2DRestrictionListC1Ev=0x08122f14 _ZN14CGMap2DServiceC2EPKci=0x0806f134 _ZTV11CGMap2DStub=0x09833118 _ZN11CGMap2DStubC1Ev=0x08d28fe8 */
#include "CGMap2DMessage.h"

extern const char map2DServiceName[] __asm__("s_098332cc");

class CGMap2DService {
public:
    CGMap2DService(const char *name, int service);
    virtual ~CGMap2DService();

private:
    char m_reserved[104];
};

class CGMap2DStub : public CGMap2DService {
public:
    CGMap2DStub();
    virtual ~CGMap2DStub();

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
    int m_states[14];
};

CGMap2DStub::CGMap2DStub() : CGMap2DService(map2DServiceName, 101)
{
    m_states[0] = 0;
    m_states[1] = 0;
    m_states[2] = 0;
    m_states[3] = 0;
    m_states[4] = 0;
    m_states[5] = 0;
    m_states[6] = 0;
    m_states[7] = 0;
    m_states[8] = 0;
    m_states[9] = 0;
    m_states[10] = 0;
    m_states[11] = 0;
    m_states[12] = 0;
    m_states[13] = 0;
}
