/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CZoomPositionC1Ev=0x081db950 _ZN10CZoomImageC1ERKS_=0x081dc6e0 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN11CMostHandleC1Ev=0x08defd08 _ZN12CMostPayloadaSERKS_=0x0807d6b4 __movstrSI12_i4=0x0804d180 */
#include "CNavDeviceIntersectionZoomCtrl.h"

CZoomPosition::CZoomPosition() : m_session(0), m_distance(0), m_scale(0), m_heading(0), m_state(0), m_type(0)
{
}

CZoomPosition &CZoomPosition::operator=(const CZoomPosition &other)
{
    if (&other != this) {
        m_session = other.m_session;
        m_distance = other.m_distance;
        m_scale = other.m_scale;
        m_heading = other.m_heading;
        m_state = other.m_state;
        m_type = other.m_type;
    }
    return *this;
}

CZoomImage::CZoomImage(const CZoomImage &other)
{
    m_image = other.m_image;
    m_position = other.m_position;
    m_handle = other.m_handle;
    m_session = other.m_session;
    m_scale = other.m_scale;
    m_size.m_width = other.m_size.m_width;
    m_size.m_height = other.m_size.m_height;
    m_palette = other.m_palette;
}
