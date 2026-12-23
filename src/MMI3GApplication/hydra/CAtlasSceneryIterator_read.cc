/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CAtlasSceneryIterator.h"

void CAtlasSceneryIterator::getPosition(SAtlasPosition &position) const
{
    CGnTraceNull trace;
    CAtlasPointer<SAtlasSceneryContainer, SAtlasPosition> origin;
    origin = m_scenery.getPart<SAtlasPosition>(&SAtlasSceneryContainer::m_position);
    position.m_x = origin.readCoordinate(&SAtlasSceneryContainer::m_x);
    position.m_y = origin.readCoordinate(&SAtlasSceneryContainer::m_y);
    position.m_z = origin.readCoordinate(&SAtlasSceneryContainer::m_z);
}
