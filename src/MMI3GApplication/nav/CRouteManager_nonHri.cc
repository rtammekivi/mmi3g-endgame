/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN13SRouteSectionC1Ev=0x08228450 _ZN19CRouteSectionFilterC1Ev=0x082022bc _ZN19CRouteSectionFilterD1Ev=0x081ff39c _ZN17SRouteSectionListC1Ev=0x081ff3c4 _ZN19CRouteSectionResultC1Ev=0x08222bdc _ZN19CRouteSectionResultD1Ev=0x081fd594 */
#include "CRouteManager.h"

extern const char textStart[] __asm__("s_09419cb0");
extern const char textEnd[] __asm__("s_09419cd8");

enum { MAX_SECTIONS = 20 };

enum {
    CHANGE_NONE = 1,
    CHANGE_NEXT = 32,
    CHANGE_ALL = 128
};

struct SRouteSection {
    SRouteSection();

    int m_0[52];
};

class CRouteSectionFilter {
public:
    CRouteSectionFilter();
    ~CRouteSectionFilter();
    void selectAll() __asm__("FUN_08202264");
    void select(int type) __asm__("FUN_0820236c");

private:
    int m_0[13];
};

struct SRouteSectionList {
    SRouteSectionList();

    SRouteSection m_sections[MAX_SECTIONS];
    SRouteSection *m_first;
    int m_4164;
    int m_index;
    int m_count;
    unsigned char m_direction;
    int m_maxDistance;
    int m_4184;
    CRouteSectionFilter m_filter;
    unsigned short m_flags;
    int m_4244;
    int m_4248;
    int m_4252;
    unsigned short m_4256;
    int m_4260;
};

class CRouteSectionResult {
public:
    CRouteSectionResult();
    virtual ~CRouteSectionResult();
    int isOk() const __asm__("FUN_081fd5b4");
    int count() const __asm__("FUN_081fd348");
    const CRouteSegment *segment() const __asm__("FUN_081fd358");
    void clear() __asm__("FUN_081fd324");
    void setMode(int mode) __asm__("FUN_081fd338");

private:
    int m_4[14];
};

class CRouteServer {
public:
    virtual ~CRouteServer();
    virtual void request(SRouteSectionList *list, CRouteSectionResult *result, int priority);
    virtual void v3();
    virtual void v4();
    virtual void wait(CRouteSectionResult *result);
};

extern "C" void *memcpy(void *target, const void *source, unsigned size);

CRouteServer *routeServer() __asm__("FUN_08223008");
void stopDatabaseStatistics() __asm__("FUN_0827d77c");
void stopServerStatistics() __asm__("FUN_0827d848");
int isEndOfTrip(int target, int index) __asm__("FUN_08201924");

SRouteSectionList::SRouteSectionList()
    : m_first(m_sections), m_4164(0), m_index(0), m_count(0), m_direction(0), m_maxDistance(0), m_4184(0), m_flags(0), m_4244(0),
      m_4248(0), m_4252(0), m_4256(0), m_4260(0)
{
}

int CRouteManager::checkNonHri(CRoute *route, int *change)
{
    *change = CHANGE_NONE;
    SRouteSectionList list;
    CRouteSectionResult result;
    memcpy(list.m_first, route->description(), sizeof(SRouteSection));
    list.m_count = -1;
    list.m_direction = 3;
    list.m_maxDistance = 1000;
    list.m_filter.selectAll();
    list.m_filter.select(9);
    list.m_4184 = 0;
    list.m_flags = 56;
    m_nonHri.setDistance(route->description()->distance());
    if (!m_nonHri.hasCount()) {
        list.m_index = -1;
        result.clear();
        result.setMode(0);
        navMarkLog->mark(textStart);
        routeServer()->request(&list, &result, 0);
        routeServer()->wait(&result);
        navMarkLog->mark(textEnd);
        stopDatabaseStatistics();
        stopServerStatistics();
        if (result.isOk() && result.count() > 0) {
            m_nonHri.start(result.count(), result.segment());
            *change = CHANGE_ALL;
        } else {
            return 0;
        }
    }
    if (!m_nonHri.isComplete() && !isEndOfTrip(m_nonHri.lastTarget(), m_nonHri.lastIndex() + 1)) {
        list.m_index = m_nonHri.lastIndex() + 1;
        result.setMode(1);
        navMarkLog->mark(textStart);
        routeServer()->request(&list, &result, 0);
        routeServer()->wait(&result);
        navMarkLog->mark(textEnd);
        stopDatabaseStatistics();
        stopServerStatistics();
        if (result.isOk()) {
            m_nonHri.advance(result.segment());
            if (*change == CHANGE_NONE)
                *change = CHANGE_NEXT;
        }
    }
    if (*change == CHANGE_NONE)
        return 0;
    return 1;
}
