/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-abs */
/* asmtree-syms: _ZN23CTmcTrackLocationTablesC1EP15CTmcTableFilter=0x08264c20 _ZN15CTmcTableLoaderC1Ev=0x08267534 _ZN14CTmcTableQueueC1Ev=0x0825631c abs=0x08049574 __movstrSI12_i4=0x0804d180 */
#pragma interface
#include "CTmcTrackLocationTables.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

struct STmcLimits {
    int m_0[3];
    unsigned m_distance;
    int m_positionAge;
};

class CTmcCodeList {
public:
    int contains(int code) __asm__("FUN_08264dbc");
    void add(int code) __asm__("FUN_08264df0");

    unsigned m_count;
    int m_codes[16];
};

extern const STmcLimits tmcLimits __asm__("d_09874a28");
extern const char textRegionalOff[] __asm__("s_0942fb08");
extern const char textNothingToLoad[] __asm__("s_0942fb2c");
extern const char textUnknownState[] __asm__("s_0942fb60");

extern "C" int abs(int value);
int navIsRegional(int kind) __asm__("FUN_08ea45a8");
void tmcReloadTables() __asm__("FUN_0825f810");

CTmcTrackLocationTables::CTmcTrackLocationTables(CTmcTableFilter *filter)
    : m_state(0), m_time(-1), m_position(tmcNoPosition), m_country(0), m_area(-1), m_near(0), m_all(0), m_filter(filter),
      m_kinds(14)
{
}

int CTmcTrackLocationTables::updatePosition()
{
    int result = -1;
    STmcPosition position = tmcCarPosition();
    int country = tmcCarState();
    int area = tmcCarCountry();
    int time = tmcPositionTime();
    if (!tmcIsNoPosition(&position)
        && (abs(time - m_time) > tmcLimits.m_positionAge || tmcIsNoPosition(&m_position) || country != m_country || m_area != area)) {
        result = 0;
        m_position = position;
        m_country = country;
        m_area = area;
        m_time = time;
    }
    return result;
}

int CTmcCodeList::contains(int code)
{
    if (!code)
        return 0;
    for (unsigned i = 0; i < m_count; i++) {
        if (m_codes[i] == code)
            return 1;
    }
    return 0;
}

void CTmcCodeList::add(int code)
{
    if (code && !contains(code)) {
        if (m_count <= 15)
            m_codes[m_count++] = code;
    }
}

void CTmcTrackLocationTables::checkRegional()
{
    if (tmcConfig->m_locationTableOverlay == 1 && ((m_kinds >> 3) & 1) && m_near) {
        int loaded = m_queue.countLoaded(m_near, 8);
        int isNearLoaded = m_queue.isLoaded(m_near, ~0U);
        int isAnyLoaded = m_queue.isLoaded(16, 8);
        if (isNearLoaded && (loaded == m_near) & !isAnyLoaded) {
            navTrace(&tmcNotice, textRegionalOff);
            m_kinds &= ~8;
        }
    }
}

unsigned CTmcTrackLocationTables::select(int isComplete)
{
    int isByCountry = 0;
    if (!navIsRegional(0))
        isByCountry = 1;
    unsigned kinds = m_kinds;
    if (isByCountry && !(selectByCountry(&m_position, m_country, m_area) ? (kinds &= 6, 1) : 0))
        return 0;
    if (!isByCountry && !selectByPosition(&m_position, m_country))
        return 0;
    unsigned missing;
    if (isComplete) {
        missing = m_queue.missing(16, ~0U);
    } else {
        missing = m_queue.missing(m_near + 1, m_kinds & ~8);
        if ((unsigned)m_all > (unsigned)m_near)
            missing |= m_queue.missing(m_all + 1, m_kinds & 8);
    }
    if (isByCountry) {
        if (missing == 4)
            return 0;
    }
    return missing & kinds;
}

int CTmcTrackLocationTables::work()
{
    int rounds = 0;
    unsigned before;
    do {
        before = m_state;
        switch (before) {
        case 0:
        case 1:
            if (updatePosition() >= 0) {
                if (m_state == 0)
                    m_state = 2;
                else
                    m_state = 3;
            }
            break;
        case 2:
        case 3:
        case 4:
            if (select(before != 4)) {
                if (load() > 0)
                    m_state = 5;
                else
                    navTrace(&tmcWarning, textNothingToLoad);
            } else if (m_state == 2) {
                m_state = 0;
            } else {
                m_state = 1;
            }
            break;
        case 5: {
            int result = m_loader.step();
            if (result > 0)
                m_state = 6;
            else if (result < 0)
                m_state = 1;
            break;
        }
        case 6:
            if (m_loader.m_state == 6) {
                tmcReloadTables();
                checkRegional();
                m_state = 4;
            }
            break;
        default:
            navTrace(&tmcProblem, textUnknownState);
            m_state = 1;
            break;
        }
        if (m_state == before)
            break;
    } while (++rounds <= 3);
    return 0;
}
