/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _ZN12CManeuverJobC1ERKS_=0x082a6f1c _ZN14CManeuverRouteC1ERKS_=0x082a6f40 _ZN14CManeuverRouteC1Ev=0x08286ec0 _ZN14CManeuverTextsC1Ev=0x0828b29c _ZN14CManeuverTextsC1ERKS_=0x082a6e60 _ZN13CManeuverKindC1Ev=0x0828b2fa _ZN15tIZManeuverDataC1Ev=0x082be244 _ZN15tIZManeuverDataC1ERKS_=0x082a6fa8 */
#include "tIZManeuverData.h"

CManeuverRoute::CManeuverRoute(const CManeuverRoute &other)
    : m_x(other.m_x), m_y(other.m_y), m_z(other.m_z), m_job(other.m_job), m_212(other.m_212), m_220(other.m_220), m_228(other.m_228), m_230(other.m_230), m_232(other.m_232), m_236(other.m_236)
{
}

CManeuverRoute &CManeuverRoute::operator=(const CManeuverRoute &other)
{
    m_x = other.m_x;
    m_y = other.m_y;
    m_z = other.m_z;
    m_job = other.m_job;
    m_212 = other.m_212;
    m_220 = other.m_220;
    m_228 = other.m_228;
    m_230 = other.m_230;
    m_232 = other.m_232;
    m_236 = other.m_236;
    return *this;
}

tIZManeuverData::tIZManeuverData() : m_4(0), m_8(0), m_12(0), m_16(0), m_20(0), m_24(0)
{
    m_12 = 0;
    memset(&m_symbols, 0, sizeof(m_symbols));
}

tIZManeuverData::tIZManeuverData(const tIZManeuverData &other)
    : m_0(other.m_0), m_4(other.m_4), m_8(other.m_8), m_12(other.m_12), m_16(other.m_16), m_20(other.m_20), m_24(other.m_24), m_texts(other.m_texts), m_route(other.m_route), m_kind(other.m_kind)
{
    memcpy(&m_symbols, &other.m_symbols, sizeof(m_symbols));
}
