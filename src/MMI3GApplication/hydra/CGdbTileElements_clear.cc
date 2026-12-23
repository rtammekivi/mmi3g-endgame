/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CGdbTileElements.h"

extern const CGnTraceContext traceClear __asm__("d_099f4b58");
extern const char s_elementOffset[] __asm__("s_099f476c");
extern const char s_paintOrderOffset[] __asm__("s_099f47a8");
extern const char s_wrongOffset[] __asm__("s_099f4790");

void CGdbTileElements::clear(int isFilled)
{
    CGnTraceScope trace(&traceClear);
    m_version = 0;
    m_0 = 0;
    m_firstPoint = m_numberOfElements;
    m_firstWay = m_numberOfElements;
    m_firstArea = m_numberOfElements;
    m_pointIndex = m_numberOfElements;
    m_wayIndex = m_numberOfElements;
    m_areaIndex = m_numberOfElements;
    m_numberOfPoints = 0;
    m_numberOfWays = 0;
    m_numberOfAreas = 0;
    m_52 = 0;
    m_54 = 0;
    m_56 = 0;
    m_58 = 0;
    m_firstRoad = 0;
    m_firstBridge = 0;
    m_40 = 0;
    m_44 = 0;
    m_48 = 0;
    m_76 = 0;
    m_80 = 0;
    m_84 = 0;
    m_88 = 0;
    m_numberOfRoads = 0;
    m_numberOfBridges = 0;
    if (isFilled) {
        if (!(m_elementOffset > sizeof(*this)))
            GN_ASSERT(&traceClear, GnError, 87, s_elementOffset, (s_wrongOffset));
        SGdbTileElement *elements =
            reinterpret_cast<SGdbTileElement *>(reinterpret_cast<char *>(this) + m_elementOffset);
        if (!(m_paintOrderOffset > sizeof(*this)))
            GN_ASSERT(&traceClear, GnError, 90, s_paintOrderOffset, (s_wrongOffset));
        unsigned short *paintOrder = reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(this) + m_paintOrderOffset);
        unsigned short *nameOrder =
            m_nameOrderOffset ? reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(this) + m_nameOrderOffset) : 0;
        for (unsigned short i = 0; i < getNumberOfElements(); i++) {
            elements[i].clear();
            paintOrder[i] = i;
            if (nameOrder)
                nameOrder[i] = i;
        }
    }
}
