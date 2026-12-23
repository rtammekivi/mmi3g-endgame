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

class CGTmcDataLock {
public:
    CGTmcDataLock(CHBMutex *mutex) : m_mutex(mutex) { lockMutex(m_mutex); }
    ~CGTmcDataLock() { unlockMutex(m_mutex); }

private:
    CHBMutex *m_mutex;
};

struct CGTmcEventLocation {
    unsigned short m_location;
    unsigned char m_subType;
    unsigned char m_table;
    unsigned char m_country;
};

struct CGTmcEvent;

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
