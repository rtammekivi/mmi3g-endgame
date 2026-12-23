/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN22CGTmcEventLocationListD1Ev=0x093499ac _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN15CGTmcEventEntryC1ERKjRKP14CGTmcEventItem=0x0934a578 _ZN15CGTmcEventEntryD1Ev=0x0934a58e __movstrSI12_i4=0x0804d180 _ZdlPv=0x0807e414 _ZN16CGTmcTileUseListD1Ev=0x093329fc _ZN16CGTmcStreetTableD1Ev=0x0931beb8 _ZN14CGTmcStreetMapC1Ev=0x0934d6d4 _ZN14CGTmcStreetMapD1Ev=0x0934c410 _ZN14CGTmcTextEntryC1ERK12CGTmcTileUseRK14CGTmcStreetMap=0x0934e8b4 _ZN14CGTmcTextEntryD1Ev=0x0934c428 _ZN16CGTmcStreetEntryC1ERKjRKP12CGTmcStreets=0x09349f86 _ZN16CGTmcStreetEntryD1Ev=0x09349f9c _ZN14CGTmcEventLinkC1ERK18CGTmcEventLocationRKj=0x0934a4f0 _ZN14CGTmcEventLinkD1Ev=0x0934a518 _ZN19CGTmcEventLinkRangeC1Ev=0x08121244 _ZN19CGTmcEventLinkRangeC1ERKiS1_=0x08121294 _ZN19CGTmcEventLinkRangeD1Ev=0x081135f0 */
#include "CGTmcData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceDeleteMessage __asm__("d_09d8ace0");
extern const char s_deleteMessage[] __asm__("s_09a13bf8");

void CGTmcData::deleteMessage(unsigned id)
{
    CHBTrace trace(&traceDeleteMessage);
    int linkCount = 0;
    int index = m_events.findKey(id);
    if (index == -1)
        return;
    for (int i = 0; i < m_events.at(index).m_event->m_tiles.count(); i++) {
        CGTmcTileUse use = m_events.at(index).m_event->m_tiles.at(i);
        int text = m_texts.insert(CGTmcTextEntry(use, CGTmcStreetMap()));
        int street = m_texts.at(text).m_streets.findKey(id);
        CGTmcStreets *streets = m_texts.at(text).m_streets.at(street).m_streets;
        streets->m_table.m_parts.resize(0, CGTmcStreetPart());
        delete m_texts.at(text).m_streets.at(street).m_streets;
        m_texts.at(text).m_streets.remove(street, street);
    }
    const CGTmcEventItem *event = m_events.at(index).m_event;
    CGTmcEventLinkRange range;
    for (int i = 0; i < event->m_locations.count(); i++) {
        const CGTmcEventLocation &location = event->m_locations.at(i);
        range = m_links.rangeOf(location);
        for (int j = range.m_first; j < range.m_last; j++) {
            if (id == m_links.at(j).m_id) {
                linkCount++;
                m_links.remove(j, j);
                break;
            }
        }
    }
    trace.info(s_deleteMessage, id, linkCount);
    delete m_events.at(index).m_event;
    m_events.remove(index, index);
}
