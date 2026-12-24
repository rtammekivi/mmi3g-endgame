/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CGDrawRouteSettingD1Ev=0x09341474 */
#include "CGDrawJob.h"

void CGDrawJob::generatePart(const CGDrawTilePointer &content, CGDrawObject *objects, const CGDrawRouteSetting &setting,
                             int relation)
{
    if (!setting.partCount())
        generateSplitRoute(content, objects);
    else
        generateRoute(content, objects, setting, relation);
}

int CGDrawJob::generateRouteTile(CGDrawTileObjectsList &tiles, const CGDrawTilePointer &content)
{
    int index = findTileIndex(content);
    int validIndex = validateTileIndex(index);
    if (content->routeType() == 4 && m_owner->m_route->isHidden())
        hbAssertFailed(1100, drawJobFile);
    CGDrawRouteSetting setting = m_owner->m_route->setting(content->routeId());
    if (!(setting->m_isActive || setting->m_parts.m_count) || setting.firstPoint() < 0) {
        if (validIndex != -1)
            m_owner->m_queue->m_tiles[validIndex].m_52[0] = 1;
        return 1;
    }
    if (!processTileInfo(tiles, content, validIndex))
        return 0;
    if (!tiles.last().m_tile.m_isCollected && index >= 0)
        m_owner->m_queue->m_tiles[index].m_52[1] = 1;
    if (!tiles.last().m_objects)
        hbAssertFailed(1126, drawJobFile);
    CGDrawObject *objects = tiles.last().m_objects;
    CGDrawShapePoint position;
    unsigned short element;
    unsigned short first;
    unsigned short second;
    int relation;
    if (validIndex < 0 || setting.isStyleChanged()) {
        if (!setting.partCount()) {
            generateSelectedRoute(content, objects, setting);
        } else {
            relation = findCarPoint(content, element, first, second, position);
            generateRoute(content, objects, setting, relation > 0);
        }
    } else if (content->routeType() == 1 && m_owner->m_isCarShown) {
        relation = findCarPoint(content, element, first, second, position);
        switch (relation) {
        case 0:
            if (m_owner->m_route->m_isSplit)
                generatePart(content, objects, setting, relation);
            break;
        case 1:
            generatePart(content, objects, setting, relation);
            break;
        }
    }
    return 1;
}
