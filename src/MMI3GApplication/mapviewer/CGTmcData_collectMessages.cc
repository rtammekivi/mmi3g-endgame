/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CGTmcEventLinkRangeC1Ev=0x08121244 _ZN19CGTmcEventLinkRangeC1ERKiS1_=0x08121294 _ZN19CGTmcEventLinkRangeD1Ev=0x081135f0 _ZN14CGTmcEventLinkC1ERK18CGTmcEventLocationRKj=0x0934a4f0 _ZN14CGTmcEventLinkD1Ev=0x0934a518 _ZN18CGTmcRowRangeTableC1Ev=0x0934a3b8 _ZN18CGTmcRowRangeTableD1Ev=0x09349a20 _ZN17CGTmcRowRangeListC1Ev=0x0808b1a4 _ZN17CGTmcRowRangeListD1Ev=0x0808b138 _ZN13CGTmcRowRangeC1ERKtS1_=0x0808b110 _ZN13CGTmcRowRangeD1Ev=0x0808b128 _ZN20CGTmcMessageRowEntryC1Ev=0x0934d19c _ZN20CGTmcMessageRowEntryC1ERKjRK18CGTmcRowRangeTable=0x0934c314 _ZN20CGTmcMessageRowEntryD1Ev=0x0934a528 _ZN18CGTmcMessageRowMapC1Ev=0x0934d1fc _ZN18CGTmcMessageRowMapD1Ev=0x0934c060 _ZN19CGTmcMessageIdEntryC1ERKjRKi=0x08073f18 _ZN19CGTmcMessageIdEntryD1Ev=0x08052edc _ZN16CGTmcStreetEntryC1ERKjRKP12CGTmcStreets=0x09349f86 _ZN16CGTmcStreetEntryD1Ev=0x09349f9c _ZN15CGTmcEventEntryC1ERKjRKP14CGTmcEventItem=0x0934a578 _ZN15CGTmcEventEntryD1Ev=0x0934a58e __movstrSI12_i4=0x0804d180 */
#include "CGTmcData.h"
#include "CGTmcGeometry.h"
#include "CHBTrace.h"

struct CGTmcMessageRowEntry {
    CGTmcMessageRowEntry();
    CGTmcMessageRowEntry(const unsigned &id, const CGTmcRowRangeTable &rows);
    ~CGTmcMessageRowEntry();

    unsigned m_id;
    CGTmcRowRangeTable m_rows;
};

struct CGTmcMessageRowMap {
    CGTmcMessageRowMap();
    ~CGTmcMessageRowMap();
    int find(const CGTmcMessageRowEntry &entry) const __asm__("FUN_0934d260");
    int findKey(const unsigned &id) const { return find(CGTmcMessageRowEntry(id, CGTmcRowRangeTable())); }
    int insert(const CGTmcMessageRowEntry &entry) __asm__("FUN_0935072c");
    int insert(const unsigned &id, const CGTmcRowRangeTable &rows) { return insert(CGTmcMessageRowEntry(id, rows)); }
    void resize(int n, const CGTmcMessageRowEntry &fill) __asm__("FUN_09350540");
    CGTmcMessageRowEntry &at(int index) __asm__("FUN_0934c330");
    int count() const { return m_count; }

    int m_count;
    int m_4[12];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceCollectMessages __asm__("d_09d8ad10");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char s_location[] __asm__("s_09a13e94");
extern const char s_element[] __asm__("s_09a13eb8");
extern const char s_oldMessage[] __asm__("s_09a13eec");
extern const char s_newMessage[] __asm__("s_09a13efc");
extern const char s_addOldMessage[] __asm__("s_09a13f0c");
extern const char s_addNewMessage[] __asm__("s_09a13f20");
extern const char s_streetCount[] __asm__("s_09a13f34");

void CGTmcData::collectMessages(CGTmcStreetSearch &search)
{
    CHBTrace trace(&traceCollectMessages);
    CGTmcEventLinkRange range;
    CGTmcMessageCode codes[100];
    unsigned id;
    int event;
    CGTmcRowRangeTable noRows;
    CGTmcStreetElement element;
    CGTmcMessageRowMap messages;
    noRows.resize(0, CGTmcRowRangeList());
    messages.resize(0, CGTmcMessageRowEntry());
    int isLast;
    unsigned short first = 0;
    search.m_tile->getElement(search.m_element, element);
    noRows.resize(2, CGTmcRowRangeList());
    do {
        unsigned short count = search.m_tile->getCodes(search.m_element, first, 100, codes);
        isLast = count < 100;
        first += 100;
        for (int i = 0; i < count; i++) {
            unsigned direction = codes[i].m_direction;
            CGTmcEventLocation location(codes[i].m_location, 1 << codes[i].m_subType, codes[i].m_table, codes[i].m_country);
            range = m_links.rangeOf(location);
            for (int j = range.m_first; j < range.m_last; j++) {
                trace.info(s_location, j, m_links.at(j).m_location.location(), m_links.at(j).m_location.subType(),
                           m_links.at(j).m_location.table(), m_links.at(j).m_location.country());
                id = m_links.at(j).m_id;
                int index = messages.findKey(id);
                if (index == -1) {
                    messages.insert(id, noRows);
                    index = messages.findKey(id);
                }
                CGTmcRowRangeTable &rows = messages.at(index).m_rows;
                if (direction > 1)
                    hbAssertFailed(1136, tmcDataSource);
                else
                    rows.at(direction).add(CGTmcRowRange(codes[i].m_first, codes[i].m_last));
            }
        }
    } while (!isLast);
    if (messages.count() > 0)
        trace.info(s_element, search.m_element, search.m_use.m_time, messages.count());
    for (int i = 0; i < messages.count(); i++) {
        id = messages.at(i).m_id;
        CGTmcRowRangeTable &rows = messages.at(i).m_rows;
        event = -1;
        if (search.m_oldIds.findKey(id) != -1) {
            trace.info(s_oldMessage, id);
            continue;
        }
        if (search.m_newIds.findKey(id) != -1) {
            trace.info(s_newMessage, id);
        } else if (search.m_streets->findKey(id) != -1) {
            trace.info(s_addOldMessage, id);
            search.m_oldIds.insert(id, 0);
            continue;
        } else {
            trace.info(s_addNewMessage, id);
            search.m_newIds.insert(id, 0);
            event = m_events.findKey(id);
            if (event == -1)
                hbAssertFailed(1195, tmcDataSource);
            else {
                const CGTmcEvent &item = *m_events.at(event).m_event;
                addCacheItem(search.m_use, item);
            }
        }
        if (rows.at(0).count() || rows.at(1).count()) {
            if (event == -1) {
                event = m_events.findKey(id);
                if (event == -1) {
                    hbAssertFailed(1210, tmcDataSource);
                    continue;
                }
            }
            CGTmcStreets *streets = search.m_streets->at(search.m_streets->findKey(id)).m_streets;
            const CGTmcEvent &item = *m_events.at(event).m_event;
            generatePolylines(*search.m_tile, item, rows, search.m_element, streets->m_table.m_parts);
            trace.info(s_streetCount, search.m_element, streets->m_table.m_parts.count());
        }
    }
}
