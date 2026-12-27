/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGTmcEventEntryC1ERKjRKP10CGTmcEvent=0x0934a578 _ZN15CGTmcEventEntryD1Ev=0x0934a58e */
#include "CHBTrace.h"

class CHBMutex;

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockMutex(CHBMutex *mutex) __asm__("FUN_0804c770");
int unlockMutex(CHBMutex *mutex) __asm__("FUN_0804bd28");

extern const CHBTraceInfo tracePrint __asm__("d_09d8acc8");
extern const char tmcDataSource[] __asm__("s_09a137d0");
extern const char textLink[] __asm__("s_09a13aa8");
extern const char textMessage[] __asm__("s_09a13820");
extern const char textLocations[] __asm__("s_09a13858");
extern const char textLocation[] __asm__("s_09a13870");
extern const char textEvents[] __asm__("s_09a13890");
extern const char textEvent[] __asm__("s_09a138a8");
extern const char textPositions[] __asm__("s_09a138b0");
extern const char textPosition[] __asm__("s_09a138c8");
extern const char textBoundingRect[] __asm__("s_09a138d4");

class CGTmcDataLock {
public:
    CGTmcDataLock(CHBMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGTmcDataLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

struct CGTmcEventCodeList {
    const unsigned short &at(int index) const __asm__("FUN_0806b67c");
    const unsigned short &operator[](int index) const { return at(index); }
    int count() const { return m_count; }

    int m_count;
    int m_0[3];
};

struct CGTmcEventLocation {
    unsigned short m_location;
    unsigned char m_subType;
    unsigned char m_table;
    unsigned char m_country;
};

struct CGTmcEventLocationList {
    const CGTmcEventLocation &at(int index) const __asm__("FUN_09349bf8");
    const CGTmcEventLocation &operator[](int index) const { return at(index); }
    int count() const { return m_count; }

    int m_count;
    int m_0[4];
};

struct CGTmcEventPoint {
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CGTmcEventPointList {
    const CGTmcEventPoint &at(int index) const __asm__("FUN_08d133ec");
    const CGTmcEventPoint &operator[](int index) const { return at(index); }
    int count() const { return m_count; }

    int m_count;
    int m_0[4];
};

struct CGTmcEventSize {
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct CGTmcEventArea {
    const CGTmcEventSize &size() const { return m_size; }
    int left() const { return m_corner.m_x; }
    int top() const { return m_corner.m_y; }
    int right() const { return m_corner.m_x + size().width(); }
    int bottom() const { return m_corner.m_y + size().height(); }

    CGTmcEventPoint m_corner;
    CGTmcEventSize m_size;
};

struct CGTmcEvent {
    CGTmcEventCodeList m_codes;
    CGTmcEventLocationList m_locations;
    CGTmcEventPointList m_points;
    CGTmcEventArea m_area;
    unsigned m_id;
};

struct CGTmcEventEntry {
    CGTmcEventEntry(const unsigned &id, CGTmcEvent *const &event);
    ~CGTmcEventEntry();

    unsigned m_id;
    CGTmcEvent *m_event;
};

struct CGTmcEventMap {
    int find(const CGTmcEventEntry &entry) const __asm__("FUN_0934d310");
    int findKey(const unsigned &id) const { return find(CGTmcEventEntry(id, 0)); }
    const CGTmcEventEntry &at(int index) const __asm__("FUN_0934b404");
    const CGTmcEventEntry &operator[](int index) const { return at(index); }
    int count() const { return m_count; }

    int m_count;
    int m_0[6];
};

struct CGTmcEventLink {
    CGTmcEventLocation m_location;
    unsigned m_id;
};

struct CGTmcEventLinkList {
    const CGTmcEventLink &at(int index) const __asm__("FUN_0934c244");
    const CGTmcEventLink &operator[](int index) const { return at(index); }
    int count() const { return m_count; }

    int m_count;
    int m_0[7];
};

class CGTmcData {
public:
    void printLinks() __asm__("FUN_0934d374");
    void printLinksAt(int location) __asm__("FUN_0934d4c0");
    void printEvent(const CGTmcEvent *event) const __asm__("FUN_0934abcc");

private:
    int m_0[13];
    CGTmcEventMap m_events;
    CGTmcEventLinkList m_links;
    int m_112[62];
    int m_mutex[2];
};

void CGTmcData::printLinks()
{
    CHBTrace trace(&tracePrint);
    CGTmcDataLock lock((CHBMutex *)m_mutex);
    for (int i = 0; i < m_links.count(); i++) {
        unsigned id = m_links[i].m_id;
        int index = m_events.findKey(id);
        if (index == -1)
            hbAssertFailed(1718, tmcDataSource);
        else
            trace.info(textLink, i, m_links[i].m_location.m_location, m_links[i].m_location.m_subType,
                       m_links[i].m_location.m_table, m_links[i].m_location.m_country, id, index);
    }
}

void CGTmcData::printLinksAt(int location)
{
    CHBTrace trace(&tracePrint);
    CGTmcDataLock lock((CHBMutex *)m_mutex);
    for (int i = 0; i < m_links.count(); i++) {
        if (m_links[i].m_location.m_location == location) {
            unsigned id = m_links[i].m_id;
            int index = m_events.findKey(id);
            if (index == -1) {
                hbAssertFailed(1692, tmcDataSource);
            } else {
                trace.info(textLink, i, m_links[i].m_location.m_location, m_links[i].m_location.m_subType,
                           m_links[i].m_location.m_table, m_links[i].m_location.m_country, id, index);
                printEvent(m_events[index].m_event);
            }
        }
    }
}

void CGTmcData::printEvent(const CGTmcEvent *event) const
{
    CHBTrace trace(&tracePrint);
    if (trace.isEnabled(8)) {
        trace.info(textMessage, event->m_id, m_events.count());
        trace.info(textLocations);
        for (int i = 0; i < event->m_locations.count(); i++)
            trace.info(textLocation, event->m_locations[i].m_location, event->m_locations[i].m_table,
                       event->m_locations[i].m_country, event->m_locations[i].m_subType);
        trace.info(textEvents);
        for (int i = 0; i < event->m_codes.count(); i++)
            trace.info(textEvent, event->m_codes[i]);
        const CGTmcEventPointList &points = event->m_points;
        trace.info(textPositions);
        for (int i = 0; i < points.count(); i++)
            trace.info(textPosition, points[i].x(), points[i].y());
        trace.info(textBoundingRect, event->m_area.left(), event->m_area.top(), event->m_area.right(), event->m_area.bottom());
    }
}
