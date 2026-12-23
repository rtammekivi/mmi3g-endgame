/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotTrace.h"
#include "SotHistory.h"

struct SCountryBasket {
    char m_0[88];
    short m_country;
    short m_region;
};

extern const char s_noMemory[] __asm__("s_09925560");
extern const char s_initialized[] __asm__("s_09925540");
extern const char s_loaded[] __asm__("s_09925520");
extern const char s_noNavigation[] __asm__("s_099254f8");
extern const char s_nullPointer[] __asm__("s_099255a8");
extern const char s_invalidTime[] __asm__("s_099256b0");
extern const char s_invalidPoint[] __asm__("s_099256d4");

int getSharedRegion(int id, SotSharedState **region, unsigned int *size) __asm__("FUN_08e82a30");
int isInvalidPoint(const SNavPoint *point) __asm__("FUN_0827c2f0");
int readBasket(int basket, void *data, unsigned int size) __asm__("FUN_08e82bdc");

int SotPositionQueue::init(SotNavigation *navigation)
{
    SotSharedState *region;
    unsigned int size;
    if (!navigation) {
        sotTrace(&sotError, s_noNavigation);
        return 1;
    }
    switch (startState(navigation)) {
    case 0:
        getSharedRegion(13, &region, &size);
        m_ring.load(region->m_positions);
        sotTrace(&sotDebug, s_loaded, m_ring.capacity(), m_ring.count());
        break;
    case 7:
        getSharedRegion(13, &region, &size);
        m_ring.init(region->m_positions);
        sotTrace(&sotDebug, s_initialized, m_ring.capacity(), m_ring.count());
        break;
    default:
        sotTrace(&sotError, s_noMemory);
        break;
    }
    return 0;
}

int SotPositionQueue::read(const SNavPosition *last, SNavPosition *position)
{
    if (m_ring.isEmpty())
        return 0;
    SNavPosition *newer = m_ring.last();
    if (!newer) {
        sotTrace(&sotError, s_nullPointer, 230);
        return 0;
    }
    int number = last->number();
    if (newer->number() == number)
        return 0;
    m_ring.rewind();
    SNavPosition *older;
    while ((older = m_ring.previous()) != 0) {
        if (older->number() == number) {
            *position = *newer;
            return 1;
        }
        newer = older;
    }
    older = m_ring.first();
    if (!older) {
        sotTrace(&sotError, s_nullPointer, 249);
        return 0;
    }
    *position = *older;
    return 1;
}

int SotPositionQueue::readLatest(const SNavPosition *last, SNavPosition *position)
{
    if (m_ring.isEmpty())
        return 0;
    SNavPosition *newest = m_ring.last();
    if (!newest) {
        sotTrace(&sotError, s_nullPointer, 263);
        return 0;
    }
    int number = last->number();
    if (number == newest->number())
        return 0;
    *position = *newest;
    return 1;
}

int SotPositionQueue::checkPosition(int time, const SNavPoint *point)
{
    if (time == 0 || time == -1) {
        sotTrace(&sotDebug, s_invalidTime);
        m_invalidCount++;
        return 0;
    }
    if (isInvalidPoint(point)) {
        sotTrace(&sotDebug, s_invalidPoint);
        m_invalidCount++;
        return 0;
    }
    return 1;
}

void SotPositionQueue::getCurrent(SNavPosition *const position)
{
    SCountryBasket basket;
    *position = m_current;
    unsigned short size = readBasket(4, &basket, sizeof(basket));
    if (size != sizeof(basket)) {
        basket.m_country = 0;
        basket.m_region = 0;
    }
    position->m_country = basket.m_country;
    position->m_region = basket.m_region;
}
