/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGuidanceDetailsC1Ev=0x082083f4 _ZN10CISPosTwidC1Eii=0x08ee22d8 _ZN10CISPosTwidC1ERKS_=0x08ee60da _ZN21CISPosJunctionPointerC1E10CISPosTwid=0x08ee616c _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 memset=0x0804b7cc __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 */
#include "CISPos.h"
#include "CRouteHandle.h"

extern const CISPosGeo noPosition __asm__("d_0943586c");
extern int systemState __asm__("d_09d11b3c");
extern const char s_setPosition[] __asm__("s_09917a54");

int isNoPosition(const CISPosGeo *position) __asm__("FUN_0827c2f0");
int xacCheckMark() __asm__("FUN_08235cbc");
int navTime() __asm__("FUN_08e882c4");
int getBasketCounter(int basket) __asm__("FUN_08e82c70");
int readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");
int currentCountry() __asm__("FUN_08ed5fd8");
int onceControl(int *state, int command) __asm__("FUN_0804b36c");
int regionCount() __asm__("FUN_08280730");
int getLayerBox(int index, int layer, int *left, int *top, int *right, int *bottom) __asm__("FUN_08ea3f8c");

struct SCurrentCountry {
    int m_0[2];
    int m_level;
    int m_12[13];
    char m_isLeaving;
};

struct SCountryPosition {
    int m_id;
    CISPosGeo m_position;
    int m_16[2];
};

struct SDestination {
    int m_0[7];
    CISPosGeo m_position;
    int m_40[10];
};

SCurrentCountry *getCurrentCountry() __asm__("FUN_08ed0858");
int getCountryPosition(int country, int level, SCountryPosition *position) __asm__("FUN_08ed0208");
int readDestination(int number, SDestination *destination) __asm__("FUN_08ecb728");

struct SLastPosition {
    int m_0[2];
    CISPosGeo m_position;
};

int readFirstPosition(SLastPosition *position) __asm__("FUN_08edb40c");
int readNextPosition(SLastPosition *position) __asm__("FUN_08edb448");
int readFirstStart(SLastPosition *position) __asm__("FUN_08edb324");
int readNextStart(SLastPosition *position) __asm__("FUN_08edb348");

class CGuidanceDetails {
public:
    CGuidanceDetails();

private:
    int m_details[60];
};

struct SGuidance {
    enum { State_Active = 2, Mode_Guiding = 41 };

    int m_0;
    int m_state;
    short m_isWaiting;
    short m_isChanged;
    int m_12[4];
    int m_mode;
    int m_32[4];
    int m_speed;
    int m_52;
    int m_56;
    int m_60[3];
    CGuidanceDetails m_details;
};

class CISPosPathSearch {
public:
    IPath *find(CISPosGeo position, int direction, int radius, int angle, float *weight, float *offset, int *isReverse) __asm__("FUN_08ee37d0");
};

void CISPosDemoRoute::reset()
{
    m_offset = 0;
    m_index = 0;
    m_isLeaving = 0;
    for (UInt32 i = 0; i < MaximumAmount; i++)
        m_links[i] = 0;
    m_last = 0;
}

int CISPosDemoRoute::getLink()
{
    int link = 0;
    if (m_index < MaximumAmount)
        link = m_links[m_index];
    if (!link)
        m_isLeaving = 0;
    return link;
}

int CISPosDemoRoute::getNextLink()
{
    int link = 0;
    if (m_index < MaximumAmount - 1)
        link = m_links[++m_index];
    if (!link)
        m_isLeaving = 0;
    return link;
}

int CISPosDemoRoute::read(int isConnected)
{
    CRouteHandle route;
    route.openCurrent();
    if (route.check() || m_isLeaving)
        return 0;
    int link = route.getLink();
    if (!link)
        return 0;
    m_offset = route.getOffset();
    for (UInt32 i = 0; i < MaximumAmount; i++) {
        m_links[i] = link;
        link = route.getNextLink();
        if (isConnected) {
            if (m_isLeaving)
                link = 0;
            CISPosTwid twid(m_links[i] & 0xffff7ffe, ~m_links[i] & 1 ? 1 : 0);
            CISPosJunctionPointer junction(twid);
            if (junction.isValid()) {
                IPathJunction *paths = junction.get();
                for (short j = 0; j < paths->getAmount(); j++) {
                    IPath *path = paths->getPath(j);
                    if (path->getTwid().getVid() == twid.getVid())
                        continue;
                    if (path->getTwid().getVid() == (link & 0xffff7ffe))
                        continue;
                    if (path->getAttributes()->getClass() > 4)
                        continue;
                    if (!path->getAttributes()->get12())
                        continue;
                    if (path->getAttributes()->isClosed(1))
                        continue;
                    if (path->getAttributes()->get20())
                        continue;
                    if (path->getAttributes()->get52())
                        continue;
                    if (!m_isLeaving) {
                        if (i > 7)
                            continue;
                    }
                    if (!path->getTwid().isReverse())
                        link = path->getTwid().getVid() | 1;
                    else
                        link = path->getTwid().getVid();
                    m_isLeaving = 1;
                    break;
                }
            }
        }
    }
    m_index = 0;
    m_last = route.getLastLink();
    return 0;
}

inline short isSystemState(int flag)
{
    return (onceControl(&systemState, 0) & flag) != 0;
}

int CISPosDemo::readGuidance(int *isGuiding)
{
    m_isLeavingCountry = 0;
    int isChanged = 0;
    SGuidance guidance;
    *isGuiding = 1;
    int country = currentCountry();
    if (country >= 65 && country <= 114) {
        SCurrentCountry *current = getCurrentCountry();
        short isDemo = isSystemState(32);
        if (isDemo) {
            if (current && current->m_isLeaving) {
                if (m_wait > 0)
                    m_wait = 0;
                m_isLeavingCountry = 1;
                return 0;
            }
        }
    }
    UInt16 time = navTime();
    int counter = getBasketCounter(7);
    if (m_counter != counter)
        m_guidanceTime = time;
    m_counter = counter;
    UInt16 elapsed = time - m_guidanceTime;
    if (elapsed > 150)
        m_wait = 300;
    if (static_cast<UInt16>(readBasket(7, &guidance, sizeof(guidance))) != sizeof(guidance)) {
        isChanged = 1;
    } else if (guidance.m_state != SGuidance::State_Active) {
        m_route.reset();
        isChanged = 1;
    } else {
        *isGuiding = guidance.m_mode == SGuidance::Mode_Guiding;
        if (guidance.m_isChanged)
            isChanged = 1;
        if (guidance.m_isWaiting)
            m_wait = 300;
    }
    if (isChanged)
        m_speed = 0.0f;
    m_targetSpeed = guidance.m_speed;
    return isChanged;
}

int CISPosDemo::getTarget(CISPosGeo *target)
{
    SCountryPosition position;
    SDestination destination;
    *target = noPosition;
    int country = currentCountry();
    if (m_isLeavingCountry) {
        SCurrentCountry *current = getCurrentCountry();
        if (current && current->m_isLeaving) {
            getCountryPosition(country, current->m_level, &position);
            *target = position.m_position;
        }
    } else {
        if (readDestination(country, &destination) >= 0)
            *target = destination.m_position;
    }
    return !isNoPosition(target);
}

static inline int isForward(int isReverse)
{
    if (isReverse)
        return 0;
    return 1;
}

void CISPosDemo::match(const CISPosGeo *position, int direction)
{
    m_summary.m_state = SPosSummary::State_OffRoad;
    m_summary.m_link = 0;
    m_result.m_kind = 8;
    m_result.m_amount = 0;
    m_result.m_roadAmount = 0;
    if (xacCheckMark() == m_mark)
        return;
    CISPosPathSearch search;
    int isReverse;
    float offset;
    float weight;
    IPath *path = search.find(*position, direction, 100, 90, &weight, &offset, &isReverse);
    int isFound = (weight >= 0.0f) & (path != 0);
    if (isFound) {
        m_summary.m_state = SPosSummary::State_OnRoad;
        m_summary.m_link = !isReverse ? path->getTwid().getVid() | 1 : path->getTwid().getVid();
        m_result.m_kind = 6;
        m_result.m_amount = 1;
        m_result.m_roadAmount = 1;
        m_result.m_candidates[0].m_vid = path->getTwid().getVid();
        m_result.m_candidates[0].m_isForward = isForward(isReverse);
        m_result.m_candidates[0].m_kind = 1;
        m_result.m_candidates[0].m_heading = direction;
        m_result.m_candidates[0].m_offset = static_cast<int>(offset + 0.5f);
    }
    if (path)
        delete path;
    m_mark = xacCheckMark();
}

void CISPosDemo::setPosition(const CISPosGeo *position, int direction)
{
    if (!position)
        return;
    int way = m_result.m_way;
    memset(&m_result, 0, sizeof(m_result));
    memset(&m_summary, 0, sizeof(m_summary));
    m_route.reset();
    m_result.m_way = way;
    if (isNoPosition(position)) {
        start();
        return;
    }
    m_mark = -1;
    match(position, direction);
    m_summary.m_version = 5;
    m_summary.m_fixState = 5;
    m_summary.m_heading = direction;
    m_summary.m_position = *position;
    m_result.m_state = 4;
    m_result.m_letter = 'D';
    m_result.m_carPosition = *position;
    m_result.m_isTurning = 1;
    m_result.m_source = 12;
    m_result.m_position = *position;
    m_result.m_direction = direction;
    navTrace(&posStartTrace, s_setPosition, position->m_x, position->m_y, direction, m_summary.m_link);
    UInt16 time = navTime();
    m_summary.m_time = time;
    m_result.m_time = time;
    m_isStarted = 1;
    m_direction = direction % 360;
}

void CISPosDemo::start()
{
    int state = 0;
    SLastPosition last;
    memset(&m_result, 0, sizeof(m_result));
    memset(&m_summary, 0, sizeof(m_summary));
    m_route.reset();
    short result = 0;
    m_result.m_way = 1000000;
    while (state <= 3) {
        switch (state) {
        case 0:
            result = readFirstPosition(&last);
            state = 1;
            break;
        case 1:
            result = readNextPosition(&last);
            if (result < 0)
                state = 2;
            break;
        case 2:
            result = readFirstStart(&last);
            state = 3;
            break;
        case 3:
            result = readNextStart(&last);
            if (result < 0)
                state = 4;
            break;
        case 4:
            result = -1;
            break;
        }
        if (result == 0) {
            for (short i = 0; i < regionCount(); i++) {
                int left;
                int top;
                int right;
                int bottom;
                if (getLayerBox(i, 1, &left, &top, &right, &bottom))
                    break;
                if (last.m_position.m_x >= left && last.m_position.m_x <= right && last.m_position.m_y >= top && last.m_position.m_y <= bottom) {
                    setPosition(&last.m_position, 0);
                    state = 4;
                    break;
                }
            }
        }
    }
}
