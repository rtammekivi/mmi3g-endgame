/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN17CLwtPoiSearchAreaC1Ev=0x08301d74 _ZN15CLwtWayObserverC1Ev=0x08f26e84 _ZN15CLwtWayObserverD1Ev=0x08f26e92 __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "CLwtPoiRouteSearcher.h"

class CRouteWay {
public:
    int check() __asm__("FUN_08ecce40");
    int getLink() __asm__("FUN_08ecd214");
    int getNextLink() __asm__("FUN_08ecd2a8");
};

class CLwtWayObserver {
public:
    CLwtWayObserver();
    ~CLwtWayObserver();
    void addPosition(int x, int y) __asm__("FUN_08f26ea0");
    void addArea(int left, int bottom, int right, int top) __asm__("FUN_08f26eae");
};

static inline int getScaled(int value) { return value * 64; }
int getPointDistance(const SLwtPosition *first, const SLwtPosition *second) __asm__("FUN_0827c6ac");
void movePoint(SLwtPosition *point, int x, int y) __asm__("FUN_0827c5a4");

int CLwtPoiRouteSearcherBase::searchRoute()
{
    int isSearched = 0;
    m_isFailed = 0;
    m_isCancelled = 0;
    m_lastArea.reset();
    m_searchedArea.reset();
    int distance = 0;
    m_distance = 0;
    if (!m_way->check()) {
        int link = m_way->getLink();
        int step = (unsigned)(m_width * 3) >> 2;
        int radius = step + m_width;
        m_areaStart = lwtNoPosition;
        m_areaAmount = 0;
        m_lastArea.reset();
        m_searchedArea.reset();
        CLwtWayObserver observer;
        while (((m_isCancelled == 0) & (link != 0)) != 0 && readLink(link) && (unsigned)m_distance < m_length) {
            if (distance < m_maximum) {
                distance += m_linkLength;
                link = m_way->getNextLink();
            } else {
                observer.addPosition(m_linkEnd.m_x, m_linkEnd.m_y);
                if (getPointDistance(&m_areaStart, &m_linkEnd) > step) {
                    SLwtPosition first = m_linkEnd;
                    SLwtPosition last = m_linkEnd;
                    movePoint(&first, -radius, -radius);
                    movePoint(&last, radius, radius);
                    CLwtPoiSearchArea area;
                    area.m_left = first.m_x;
                    area.m_bottom = first.m_y;
                    area.m_right = last.m_x;
                    area.m_top = last.m_y;
                    if (m_areaAmount >= AreaAmount) {
                        observer.addArea(m_area.m_left, m_area.m_bottom, m_area.m_right, m_area.m_top);
                        finishAreas();
                    } else if (m_areaAmount > 2) {
                        CLwtPoiSearchArea extended = area;
                        extended.extend(m_area);
                        if (getScaled(extended.m_right - extended.m_left) * getScaled(extended.m_top - extended.m_bottom) > (int)(m_areaAmount * getScaled(m_width) * getScaled(m_width) * 5)) {
                            observer.addArea(m_area.m_left, m_area.m_bottom, m_area.m_right, m_area.m_top);
                            finishAreas();
                        }
                    }
                    if (!m_areaAmount)
                        m_area = area;
                    else
                        m_area.extend(area);
                    m_areas[m_areaAmount++] = area;
                    observer.addArea(area.m_left, area.m_bottom, area.m_right, area.m_top);
                    m_areaStart = m_linkEnd;
                }
                link = m_way->getNextLink();
                m_distance += m_linkLength;
            }
        }
        if (m_areaAmount)
            finishAreas();
        isSearched = m_isFailed ^ 1;
    }
    return isSearched;
}
