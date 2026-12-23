/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGTmcEventEntryC1ERKjRKP14CGTmcEventItem=0x0934a578 _ZN15CGTmcEventEntryD1Ev=0x0934a58e _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CGTmcStreetTableC1Ev=0x0931bf28 _ZN16CGTmcStreetTableD1Ev=0x0931beb8 _ZN14CGTmcStreetMapC1Ev=0x0934d6d4 _ZN14CGTmcStreetMapD1Ev=0x0934c410 _ZN14CGTmcTextEntryC1ERK12CGTmcTileUseRK14CGTmcStreetMap=0x0934e8b4 _ZN14CGTmcTextEntryD1Ev=0x0934c428 _ZN16CGTmcStreetEntryC1ERKjRKP12CGTmcStreets=0x09349f86 _ZN16CGTmcStreetEntryD1Ev=0x09349f9c */
#include "CGTmcData.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceAddCacheItem __asm__("d_09d8acd4");
extern const char s_addCacheItem[] __asm__("s_09a13ba4");
extern const char s_streetsExist[] __asm__("s_09a13bd0");

void CGTmcData::addCacheItem(CGTmcTileUse use, const CGTmcEvent &event)
{
    CHBTrace trace(&traceAddCacheItem);
    trace.info(s_addCacheItem, use.m_tile, use.m_time, event.m_id);
    unsigned id = event.m_id;
    CGTmcStreets *streets = new CGTmcStreets;
    int text = m_texts.insert(CGTmcTextEntry(use, CGTmcStreetMap()));
    if (!m_texts.at(text).m_streets.insert(id, streets)) {
        trace.error(s_streetsExist, id);
        delete streets;
    }
    int index = m_events.findKey(id);
    if (m_events.at(index).m_event->m_tiles.find(use) == -1)
        m_events.at(index).m_event->m_tiles.append(use);
}
