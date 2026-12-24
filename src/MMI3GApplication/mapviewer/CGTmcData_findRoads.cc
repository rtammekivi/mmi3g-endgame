/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGTmcMessageIdEntryC1Ev=0x080742f4 _ZN19CGTmcMessageIdEntryC1ERKjRKi=0x08073f18 _ZN19CGTmcMessageIdEntryD1Ev=0x08052edc _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN14CGTmcEventAreaC1Ev=0x080bbd60 _ZN14CGTmcAreaEntryC1ERK12CGTmcTileUseRK14CGTmcEventArea=0x09349f58 _ZN14CGTmcAreaEntryD1Ev=0x09349f78 _ZN14CGTmcStreetMapC1Ev=0x0934d6d4 _ZN14CGTmcStreetMapD1Ev=0x0934c410 _ZN14CGTmcTextEntryC1ERK12CGTmcTileUseRK14CGTmcStreetMap=0x0934e8b4 _ZN14CGTmcTextEntryD1Ev=0x0934c428 _ZN16CGTmcStreetEntryC1ERKjRKP12CGTmcStreets=0x09349f86 _ZN16CGTmcStreetEntryD1Ev=0x09349f9c __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "CGTmcData.h"
#include "CGTmcGeometry.h"
#include "CHBTrace.h"

int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

extern const CHBTraceInfo traceFindRoads __asm__("d_09d8ad64");
extern const char s_events[] __asm__("s_09a13f98");
extern const char s_cached[] __asm__("s_09a13fb8");
extern const char s_generated[] __asm__("s_09a13fd4");

void CGTmcData::findRoads(const CGTmcTileList &tiles, const CGTmcStyles *styles, CGTmcStreetPartList &roads,
                          CGTmcStreetSearch &search)
{
    CHBTrace trace(&traceFindRoads);
    trace.info(s_events, m_events.count());
    search.m_ids.clear();
    if (styles) {
        lockMutex(&m_mutex);
        roads.clear();
        m_uses.reserve(tiles.count());
        for (search.m_tileIndex = 0; search.m_tileIndex < tiles.count() && !*search.m_isAborted; search.m_tileIndex++) {
            search.m_tile = &tiles.at(search.m_tileIndex);
            if (search.m_tile->isValid()) {
                search.m_newIds.clear();
                search.m_oldIds.clear();
                search.m_use.m_tile = (*search.m_tile)->m_source->info()->m_id;
                search.m_use.m_time = (*search.m_tile)->m_time;
                search.m_area = m_tiles.findKey(search.m_use);
                if (search.m_area == -1) {
                    m_tiles.insert(search.m_use, CGTmcEventArea());
                    addMRU(search.m_use);
                } else {
                    if (trace.isEnabled(64))
                        trace.debug(s_cached, search.m_use.m_tile, search.m_use.m_time);
                    updateMRU(search.m_use);
                }
                search.m_text = m_texts.findKey(search.m_use);
                search.m_firstElement = (*search.m_tile)->m_geometry->firstElement(1, -1);
                search.m_lastElement = (*search.m_tile)->m_geometry->lastElement(1, -1);
                search.m_streets = &m_texts.at(search.m_text).m_streets;
                if ((unsigned)search.m_firstElement < (*search.m_tile)->m_geometry->elementCount()) {
                    for (search.m_element = search.m_firstElement; search.m_element <= search.m_lastElement; search.m_element++)
                        collectMessages(search);
                }
                for (search.m_idIndex = 0; search.m_idIndex < search.m_oldIds.count(); search.m_idIndex++)
                    search.m_ids.insert(search.m_oldIds.at(search.m_idIndex).m_id, 0);
                for (search.m_idIndex = 0; search.m_idIndex < search.m_newIds.count(); search.m_idIndex++)
                    search.m_ids.insert(search.m_newIds.at(search.m_idIndex).m_id, 0);
            }
        }
        trace.info(s_generated, search.m_ids.count(), roads.count());
        for (int i = 0; i < search.m_ids.count() && !*search.m_isAborted; i++) {
            const CGTmcMessageIdSet &ids = search.m_ids;
            search.m_id = ids.at(i).m_id;
            search.m_partCount = roads.count();
            for (search.m_tileIndex = 0; search.m_tileIndex < tiles.count() && !*search.m_isAborted; search.m_tileIndex++) {
                const CGTmcTile &tile = tiles.at(search.m_tileIndex);
                if (tile.isValid()) {
                    search.m_tile = &tile;
                    search.m_use.m_tile = tile->m_source->info()->m_id;
                    search.m_use.m_time = (*search.m_tile)->m_time;
                    search.m_text = m_texts.findKey(search.m_use);
                    CGTmcStreetMap &streets = m_texts.at(search.m_text).m_streets;
                    search.m_street = streets.findKey(search.m_id);
                    if (search.m_street != -1) {
                        const CGTmcStreetPartList &parts = streets.at(search.m_street).m_streets->m_table.m_parts;
                        for (int j = 0; j < parts.count(); j++) {
                            roads.append(parts.at(j));
                            joinLast(search.m_partCount, roads);
                        }
                    }
                }
            }
        }
        if (roads.count() > 0 && !*search.m_isAborted) {
            int i;
            int last = roads.count() - 1;
            while (last >= 0 && roads.at(last).m_points.count() == 0)
                last--;
            for (i = 0; i < last; i++) {
                if (roads.at(i).m_points.count() == 0) {
                    roads.at(i).m_points.swap(roads.at(last).m_points);
                    roads.at(i).m_codes.swap(roads.at(last).m_codes);
                    roads.at(i).m_element = roads.at(last).m_element;
                    roads.at(i).m_direction = roads.at(last).m_direction;
                    roads.at(i).m_side = roads.at(last).m_side;
                    roads.at(i).m_isOnRoute = roads.at(last).m_isOnRoute;
                    while (i <= last && roads.at(last).m_points.count() == 0)
                        last--;
                }
            }
            roads.resize(last + 1, CGTmcStreetPart());
            for (i = 0; i < roads.count(); i++) {
                if (roads.at(i).m_direction < 0)
                    reverse(roads.at(i));
            }
        }
        unlockMutex(&m_mutex);
    }
}
