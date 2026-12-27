/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 */
#include "CISPos.h"

extern const char s_relVal[] __asm__("s_099184dc");
extern const char s_file[] __asm__("s_099184f4");
extern const char s_double[] __asm__("s_09918544");
extern const char s_klmnRange[] __asm__("s_0991855c");
extern const char s_limit[] __asm__("s_09918578");
extern const char s_wait[] __asm__("s_09918590");
extern const char s_uturnLong[] __asm__("s_099185a8");
extern const char s_uturnFar[] __asm__("s_099185c4");
extern const char s_zombie[] __asm__("s_099185e0");
extern const char s_startup[] __asm__("s_099185f8");

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int isNoPosition(const CISPosGeo &position) __asm__("FUN_0827c2f0");
int getDistance(const CISPosGeo &first, const CISPosGeo &second) __asm__("FUN_0827c6ac");
int operator!=(const CISPosTwid &left, const CISPosTwid &right) __asm__("FUN_08eeebb4");

int CISPosFaltRelValCleanup::cleanup()
{
    int amount = 0;
    m_man->count();
    int limit = 200;
    if (m_man->m_active == 1)
        limit += 100;
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state != CISPosFalt::State_50 && limit < falt->m_match.getMatchValue()) {
            falt->kill(s_relVal, 0);
            amount++;
        }
    }
    return amount;
}

static inline int isDifferent(int first, int second, int state)
{
    return (first == state && second != state) || (second == state && first != state);
}

int CISPosFaltDoubleCleanup::cleanup()
{
    int amount = 0;
    if (!m_man)
        assertFailed(0, s_file, 128);
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state == CISPosFalt::State_50)
            continue;
        for (CISPosFalt *other = falt->m_next; other; other = other->m_next) {
            if (other->m_state == CISPosFalt::State_50)
                continue;
            int isSame = !(falt->getPath()->getTwid() != other->getPath()->getTwid());
            if (!isSame)
                continue;
            int first = falt->m_state;
            int second = other->m_state;
            if (isDifferent(first, second, CISPosFalt::State_51) || isDifferent(first, second, CISPosFalt::State_54))
                continue;
            if (falt->m_match.getMean() > other->m_match.getMean()) {
                falt->kill(s_double, 0);
                break;
            }
            other->kill(s_double, 0);
            amount++;
        }
    }
    return amount;
}

int CISPosFaltKlmnRangeCleanup::getRange()
{
    CISPosCar &car = getPosition()->m_car;
    return static_cast<int>(car.m_deviationX * car.m_deviationX + car.m_deviationY * car.m_deviationY);
}

int CISPosFaltKlmnRangeCleanup::cleanup()
{
    if (!m_man)
        assertFailed(0, s_file, 209);
    int limit = getRange();
    if (limit < 1300)
        limit = 1300;
    int amount = 0;
    CISPosFalt *best = m_man->best();
    if (!best)
        return amount;
    const CISPosGeo &position = best->m_position;
    if (!isNoPosition(position)) {
        for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
            if (falt != best && !isNoPosition(falt->m_position)) {
                int distance = getDistance(falt->m_position, position);
                distance *= distance;
                if (falt->m_road.m_state)
                    limit *= 2;
                if (limit < distance) {
                    distance = getDistance(falt->m_position, *getLastPosition());
                    distance *= distance;
                    if (limit < distance) {
                        falt->kill(s_klmnRange, 0);
                        amount++;
                    }
                }
            }
        }
    }
    return amount;
}

static inline int isActive(const CISPosFalt *falt)
{
    return __builtin_expect(falt->m_state == CISPosFalt::State_52, 1) || falt->m_state == CISPosFalt::State_53;
}

int CISPosFaltLimitCleanup::cleanup()
{
    int sum = 0;
    int amount = 0;
    if (!m_man)
        assertFailed(0, s_file, 288);
    m_man->count();
    if (m_man->m_active > 3) {
        CISPosFalt *falt;
        for (falt = m_man->m_used; falt; falt = falt->m_next) {
            if (isActive(falt)) {
                sum += falt->m_match.getMean();
                amount++;
            }
        }
        if (amount > 3) {
            int limit = sum / amount * 2;
            amount = 0;
            for (falt = m_man->m_used; falt; falt = falt->m_next) {
                if (isActive(falt) && falt->getPath()->getAttributes()->getState() && falt->getPath()->getAttributes()->getState() != 3 && falt->getPath()->getAttributes()->getState() != 1 && falt->m_match.getMean() > limit) {
                    falt->kill(s_limit, 0);
                    amount++;
                }
            }
            return amount;
        }
    }
    return 0;
}

int CISPosFaltWaitCleanup::cleanup()
{
    int amount = 0;
    if (!m_man)
        assertFailed(0, s_file, 361);
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state == CISPosFalt::State_51 && falt->m_84 > 25) {
            for (CISPosFalt *other = m_man->m_used; other; other = other->m_next) {
                if (other->m_state == CISPosFalt::State_52 && other->m_match.getMean() < falt->m_match.getMean() && getDistance(falt->m_position, other->m_position) > 25) {
                    falt->kill(s_wait, 0);
                    amount++;
                    break;
                }
            }
        }
    }
    return amount;
}

int CISPosFaltUturnCleanup::cleanup()
{
    int amount = 0;
    if (!m_man)
        assertFailed(0, s_file, 429);
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state == CISPosFalt::State_54) {
            if (falt->m_distance.m_way > 25) {
                falt->kill(s_uturnLong, 0);
                amount++;
                break;
            }
            for (CISPosFalt *other = m_man->m_used; other; other = other->m_next) {
                if (other->m_state == CISPosFalt::State_52 && other->m_match.getMean() < falt->m_match.getMean() && getDistance(falt->m_position, other->m_position) > 10) {
                    falt->kill(s_uturnFar, 0);
                    amount++;
                    break;
                }
            }
        }
    }
    return amount;
}

int CISPosFaltZombieCleanup::cleanup()
{
    int amount = 0;
    if (!m_man)
        assertFailed(0, s_file, 503);
    for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
        if (falt->m_state == CISPosFalt::State_62 && (falt->m_104 > 20 || m_man->m_state == CISPosFalt::State_60)) {
            falt->m_state = 0;
            falt->kill(s_zombie, 0);
            amount++;
        }
    }
    return amount;
}

int CISPosFaltStartupCleanup::cleanup()
{
    int amount = 0;
    if (!getLastPosition()->m_x && !getLastPosition()->m_y) {
        if (!m_man)
            assertFailed(0, s_file, 552);
        for (CISPosFalt *falt = m_man->m_used; falt; falt = falt->m_next) {
            if (falt->m_state != CISPosFalt::State_50)
                falt->kill(s_startup, 0);
            amount++;
        }
    }
    return amount;
}
