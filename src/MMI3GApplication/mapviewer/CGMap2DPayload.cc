/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGMap2DPoiListC1Ev=0x08d28dac _ZN16CGMap2DSelectionC1Ev=0x08d32a78 _ZN16CGMap2DRouteListC1Ev=0x08d28e28 _ZN13CGMap2DStatusC1Ev=0x081138a8 _ZN22CGMap2DRestrictionListC1Ev=0x08122f14 _ZN18CGMap2DCameraStateC1Ev=0x08d30aa4 _ZN11CGMap2DAreaC1Ev=0x08d31cb4 _ZN14CGMap2DPayloadC1Ev=0x08d2d4d0 _ZN14CGMap2DPayloadC1ER14CHBInputStream=0x08d2ddd4 _ZN14CGMap2DPayloadC1ERKS_=0x08d2df44 */
#include "CGMap2DMessage.h"

CGMap2DPayload::CGMap2DPayload()
{
}

CGMap2DPayload::CGMap2DPayload(CHBInputStream &stream)
{
    stream >> *this;
}

CGMap2DPayload::CGMap2DPayload(const CGMap2DPayload &other)
{
    *this = other;
}

CGMap2DArea &CGMap2DArea::operator=(const CGMap2DArea &other)
{
    m_topLeft = other.m_topLeft;
    m_bottomRight = other.m_bottomRight;
    m_type = other.m_type;
    m_scale = other.m_scale;
    m_rect = other.m_rect;
    m_rotation = other.m_rotation;
    m_layer = other.m_layer;
    m_offset[0] = other.m_offset[0];
    m_offset[1] = other.m_offset[1];
    return *this;
}
