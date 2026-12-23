/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbContentPointIterator.h"
#include "CGdbTileAccessor.h"

void CGdbContentPointIterator::start()
{
    if (m_32 || !m_16)
        m_hasAngle = 0;
}

void CGdbContentPointIterator::setElement(const SGdbTileElement *element)
{
    unsigned type = element->m_type;
    unsigned offset = static_cast<unsigned short>(element->m_8);
    unsigned count = element->m_numberOfPoints;
    int geometry = 0;
    int hasEdges = 0;
    int isFace = 0;
    if (type == GdbWay) {
        geometry = element->getWayAttributes() >> 15 & 3;
        hasEdges = element->getWayAttributes() >> 30 & 1;
    } else if (type == GdbArea) {
        if (element->getAreaAttributes() >> 6 & 1)
            isFace = 1;
    }
    setPoints(type, offset, count, geometry, hasEdges, isFace);
}
