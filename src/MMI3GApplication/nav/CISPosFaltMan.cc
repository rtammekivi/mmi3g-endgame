/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosFaltC1Ev=0x08ee4e08 _ZN13CISPosFaltManC1Ev=0x08ee5124 _ZN16CISPosPHGeometryC1Ev=0x08eec2e4 _ZN15CISPosBendCheckC1Ev=0x08eeae10 _ZN26CISPosFaltKlmnRangeCleanupC1Ev=0x08ee4f60 _ZN23CISPosFaltRelValCleanupC1Ev=0x08ee4f84 _ZN23CISPosFaltDoubleCleanupC1Ev=0x08ee4fa8 _ZN22CISPosFaltLimitCleanupC1Ev=0x08ee4fcc _ZN21CISPosFaltWaitCleanupC1Ev=0x08ee4ff0 _ZN22CISPosFaltUturnCleanupC1Ev=0x08ee5014 _ZN23CISPosFaltZombieCleanupC1Ev=0x08ee5038 _ZN24CISPosFaltStartupCleanupC1Ev=0x08ee505c memset=0x0804b7cc memcpy=0x08049910 __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CISPos.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

extern const char s_tunnelOff[] __asm__("s_09917804");
extern const char s_tunnelOn[] __asm__("s_09917814");
extern const char s_wrongFalt[] __asm__("s_09917824");
extern const char s_checkRemaining[] __asm__("s_0991782c");
extern const char s_killAll[] __asm__("s_09917844");
extern const char s_noFalt[] __asm__("s_0991784c");
extern const char s_reuseFalt[] __asm__("s_09917854");
extern const char s_noVid[] __asm__("s_09917860");
extern const char s_loadVersion[] __asm__("s_09917874");
extern const char s_wrongFaltVersion[] __asm__("s_099178a0");
extern const char s_loadVid[] __asm__("s_099178bc");
extern const char s_loadDirection[] __asm__("s_099178e4");
extern const char s_version[] __asm__("s_0991790c");
extern const char s_wrongVersion[] __asm__("s_09917930");
extern const char s_count[] __asm__("s_09917950");
extern const char s_tooMany[] __asm__("s_09917970");
extern SPosTrace posDetailTrace __asm__("d_09d2ab18");

void clearCarriers() __asm__("FUN_08ed325c");
void addCarrier(short carrier) __asm__("FUN_08ed3338");
void reportWrongFalt() __asm__("FUN_08ee7208");
int compareFalts(CISPosFalt *const *left, CISPosFalt *const *right) __asm__("FUN_08ee603c");

void CISPosCar::setTunnelPosition(const CISPosGeo &position)
{
    m_tunnelPosition = position;
}

void CISPosFaltMan::count()
{
    m_active = 0;
    for (CISPosFalt *falt = m_used; falt; falt = falt->m_next) {
        switch (falt->m_state) {
        case CISPosFalt::State_52:
        case CISPosFalt::State_53:
        case CISPosFalt::State_54:
        case CISPosFalt::State_56:
        case CISPosFalt::State_58:
        case CISPosFalt::State_59:
        case CISPosFalt::State_60:
        case CISPosFalt::State_62:
        case CISPosFalt::State_64:
            m_active++;
            break;
        }
    }
}

void CISPosFaltMan::reset()
{
    for (short i = 0; i < MaximumAmount; i++) {
        m_items[i].reset();
        m_items[i].m_index = i;
        m_items[i].m_next = &m_items[i + 1];
        m_order.m_falts[i] = &m_items[i];
    }
    m_items[MaximumAmount - 1].m_next = 0;
    m_free = &m_items[0];
    m_used = 0;
    m_maximumAmount = 0;
    m_maximumRank = 0;
    m_marks = 0;
    m_active = 0;
    m_age = 0;
    m_amount = 0;
    m_state = CISPosFalt::State_51;
    m_flags = 0;
    m_serpentine = 0;
    m_delay = 0;
    m_tunnelWay = 0;
}

CISPosFaltMan::CISPosFaltMan()
    : m_amount(0), m_active(0), m_state(0), m_flags(0), m_age(0), m_maximumAmount(0), m_free(0), m_used(0), m_maximumRank(0), m_serpentine(0), m_marks(0), m_delay(0),
      m_tunnelWay(0)
{
    m_klmnRange.m_man = this;
    m_relVal.m_man = this;
    m_double.m_man = this;
    m_limit.m_man = this;
    m_wait.m_man = this;
    m_uturn.m_man = this;
    m_zombie.m_man = this;
    m_startup.m_man = this;
    reset();
}

void CISPosFaltMan::save(CISPosWriter &stream)
{
    stream.write(100);
    int amount = m_amount;
    if (amount > 5)
        amount = 5;
    stream.write(amount);
    clearCarriers();
    for (int i = 0; i < amount; i++) {
        CISPosFalt *falt = m_order.m_falts[i];
        falt->save(stream);
        addCarrier(falt->getCarrier());
    }
}

int CISPosFaltMan::leaveTunnel(int reason)
{
    if (reason != CISPosFalt::State_61)
        return 1;
    CISPosFalt *falt = m_order.m_falts[0];
    if (falt->getPath()->getLength() < 20.0f || !falt->isInside())
        return 0;
    if (m_active == 1) {
        CISPosGeo position = getPosition()->m_flash.m_position;
        short heading = m_order.m_falts[0]->m_heading;
        getPosition()->m_car.setTunnelExit(position, m_active == 1, heading);
        getPosition()->m_car.setTunnelPosition(position);
    }
    getPosition()->m_flash.reset();
    navTrace(&posNoticeTrace, s_tunnelOff);
    return 1;
}

int CISPosFaltMan::isInTunnel(int state)
{
    int isInside = 0;
    CISPosFalt *falt = m_order.m_falts[0];
    if (falt->getPath()->getAttributes()->get56()) {
        if (m_active == 1) {
            if (state != CISPosFalt::State_61) {
                if ((falt->m_distance.m_way > 40 || falt->m_distance.m_heading > 15) && getPosition()->m_car.isTurning()) {
                CISPosGeo position = getPosition()->m_flash.m_position;
                getPosition()->m_car.setTunnelPosition(position);
                m_tunnelWay = 0;
                navTrace(&posNoticeTrace, s_tunnelOn);
                isInside = 1;
                }
            } else {
                isInside = 1;
            }
        } else if (state == CISPosFalt::State_61) {
            isInside = leaveTunnel(CISPosFalt::State_61);
            isInside ^= 1;
        }
    } else if (state == CISPosFalt::State_61) {
        if (m_active == 1 && m_tunnelWay <= 100) {
            m_tunnelWay += getVehicle()->m_speed;
            isInside = 1;
        } else {
            isInside = leaveTunnel(CISPosFalt::State_61);
            isInside ^= 1;
        }
    }
    return isInside;
}

void CISPosFaltMan::updateState()
{
    int state = m_state;
    if (m_amount && m_order.m_falts[0]) {
        if (state == CISPosFalt::State_56 && ((m_flags >> 2) & 1))
            return;
        if (m_order.m_falts[0]->getPath()->getAttributes()->get48()) {
            m_state = CISPosFalt::State_58;
            getPosition()->m_history.enter();
        } else if (isInTunnel(state)) {
            m_state = CISPosFalt::State_61;
        } else if (!m_order.m_falts[0]->getPath()->getAttributes()->getState() && m_order.m_falts[0]->isTunnelPossible()) {
            m_state = CISPosFalt::State_59;
        } else if (m_order.m_falts[0]->getPath()->getAttributes()->isTunnel()) {
            if (m_state != CISPosFalt::State_60)
                m_state = CISPosFalt::State_60;
        } else {
            m_state = m_order.m_falts[0]->m_state;
        }
    } else {
        m_state = 0;
    }
    if (state != m_state) {
        if (state == CISPosFalt::State_58)
            getPosition()->m_history.leave();
        if (state == CISPosFalt::State_61) {
            int isLost = (m_state == CISPosFalt::State_56) | (m_state == CISPosFalt::State_58);
            if (isLost) {
                leaveTunnel(CISPosFalt::State_61);
            } else if (!m_state) {
                m_tunnelWay = 0;
                getPosition()->m_flash.reset();
            }
        }
    }
}

void CISPosFaltMan::sort()
{
    int amount = 0;
    CISPosFalt *last = best();
    for (CISPosFalt *falt = m_used; falt; falt = falt->m_next) {
        m_order.m_falts[amount] = falt;
        amount++;
    }
    if (amount) {
        sortFalts(m_order.m_falts, amount, sizeof(m_order.m_falts[0]), compareFalts);
        CISPosFalt *next = best();
        int isChanged = (last != next) & (last != 0);
        if (isChanged) {
            if (next)
                last->m_match.m_60 = next->m_match.m_60 + 1;
        }
        int minimum = 0x7fffffff;
        int maximum = 0;
        for (int i = 0; i < amount; i++) {
            m_order.m_falts[i]->m_rank = i;
            int value = m_order.m_falts[i]->m_match.m_60;
            if (value < minimum)
                minimum = value;
            if (value > maximum)
                maximum = value;
        }
        m_maximumRank = maximum;
        if (minimum == 0x7fffffff)
            minimum = 0;
        for (int i = 0; i < amount; i++)
            m_order.m_falts[i]->m_match.m_60 -= minimum;
    }
}

void CISPosFaltMan::removeDead()
{
    if (m_amount > m_maximumAmount)
        m_maximumAmount = m_amount;
    m_flags = 0;
    if (m_used) {
        CISPosFalt **link = &m_used;
        CISPosFalt *falt = m_used;
        do {
            if (falt != &m_items[falt->m_index]) {
                navTrace(&posStateTrace, s_wrongFalt);
                reportWrongFalt();
            }
            if (falt->m_state == CISPosFalt::State_50) {
                falt->clear();
                *link = falt->m_next;
                falt->m_next = m_free;
                m_free = falt;
                falt = *link;
                m_amount--;
            } else {
                m_flags |= falt->getFlags();
                link = &falt->m_next;
                falt = falt->m_next;
            }
        } while (falt);
    }
}

char CISPosFaltMan::removeExcess()
{
    int amount = m_amount;
    int excess = amount - 8;
    if (excess <= 0)
        return 0;
    for (int i = excess; i > 0; i--) {
        m_order.m_falts[amount - 1]->kill(s_checkRemaining, 0);
        amount--;
    }
    removeDead();
    return excess;
}

void CISPosFaltMan::killAll(int isForced)
{
    for (CISPosFalt *falt = m_used; falt; falt = falt->m_next)
        falt->kill(s_killAll, isForced);
    removeDead();
}

void CISPosFaltMan::start(CISPosFalt *falt)
{
    if (falt) {
        falt->m_offset = getPosition()->m_flash.m_startOffset;
        if (isStarting())
            falt->m_state = CISPosFalt::State_52;
        else
            falt->m_state = CISPosFalt::State_53;
    }
}

int CISPosFaltMan::mark(CISPosFalt *falt)
{
    int isMarked = 0;
    if (falt) {
        if (m_marks > 0) {
            falt->m_distance.m_isMarked = 1;
            m_marks--;
        }
        if (getState() != CISPosFalt::State_59 && getState() != CISPosFalt::State_60 && getState() != CISPosFalt::State_58) {
            isMarked = m_bendCheck.hasBend(falt->getPath());
            falt->m_distance.m_isMarked = isMarked;
        }
    }
    return isMarked;
}

CISPosFalt *CISPosFaltMan::create(int vid, int isReverse)
{
    if (!vid)
        return 0;
    if (!m_free) {
        removeDead();
        if (!m_free) {
            navTrace(&posDetailTrace, s_noFalt);
            return 0;
        }
        navTrace(&posDetailTrace, s_reuseFalt);
    }
    CISPosFalt *falt = m_free;
    m_free = falt->m_next;
    falt->m_next = m_used;
    m_used = falt;
    m_amount++;
    if (falt->init(vid, isReverse)) {
        mark(falt);
        return falt;
    }
    falt->kill(s_noVid, 0);
    return 0;
}

void CISPosFaltMan::loadFalt(CISPosReader &stream)
{
    CISPosPHGeometry geometry;
    char isReverse;
    int version;
    int vid;
    stream.read(version);
    navTrace(&posInfoTrace, s_loadVersion, version);
    switch (version) {
    default:
        navTrace(&posErrorTrace, s_wrongFaltVersion, version);
        return;
    case 102:
        geometry.load(stream);
    case 100:
        break;
    }
    stream.readLong(vid);
    navTrace(&posInfoTrace, s_loadVid, vid);
    stream.readFlag(isReverse);
    navTrace(&posInfoTrace, s_loadDirection, isReverse);
    if (vid) {
        CISPosFalt *falt = create(vid, isReverse != 0);
        if (falt) {
            start(falt);
            falt->init(0);
            memcpy(&falt->m_geometry, &geometry, 30);
            falt->load(stream);
        }
    }
}

void CISPosFaltMan::load(CISPosReader &stream)
{
    int version;
    int amount;
    stream.read(version);
    navTrace(&posInfoTrace, s_version, version);
    switch (version) {
    case 100:
        break;
    default:
        navTrace(&posErrorTrace, s_wrongVersion, version);
        return;
    }
    stream.read(amount);
    navTrace(&posInfoTrace, s_count, amount);
    if (amount > 5) {
        amount = 0;
        navTrace(&posErrorTrace, s_tooMany);
    }
    for (int i = 0; i < amount; i++)
        loadFalt(stream);
}

void CISPosFaltMan::clearFlags()
{
    for (CISPosFalt *falt = m_used; falt; falt = falt->m_next)
        falt->m_flags &= ~1;
}

int compareFalts(CISPosFalt *const *left, CISPosFalt *const *right)
{
    CISPosFalt *first = *left;
    CISPosFalt *second = *right;
    if (first->getState() == CISPosFalt::State_51 && second->getState() != CISPosFalt::State_51)
        return 1;
    if (second->getState() == CISPosFalt::State_51 && first->getState() != CISPosFalt::State_51)
        return -1;
    if (first->getState() == CISPosFalt::State_54 && (second->getState() == CISPosFalt::State_52 || second->getState() == CISPosFalt::State_64))
        return 1;
    if (second->getState() == CISPosFalt::State_54 && (first->getState() == CISPosFalt::State_52 || first->getState() == CISPosFalt::State_64))
        return -1;
    int leftScore = first->m_match.m_mean;
    leftScore += first->m_match.m_60 * 16;
    int rightScore = second->m_match.m_mean;
    rightScore += second->m_match.m_60 * 16;
    return leftScore - rightScore;
}
