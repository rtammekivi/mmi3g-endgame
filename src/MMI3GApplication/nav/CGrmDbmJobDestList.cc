/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#pragma interface
#include "CGrmDbmJob.h"
#include "STripInfo.h"
#include "navTrace.h"

extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern const char s_tripChanged[] __asm__("s_0941d670");

int isTripIndex(int index, int size) __asm__("FUN_0820ba72");
int storeCurrentPosition(int trip, int destination) __asm__("FUN_08201b0c");

class CDestinationTour {
public:
    void init() __asm__("FUN_08ecb414");
    void add(int destination) __asm__("FUN_08ecb4a0");

private:
    int m_data[21];
};

struct SStartDestination {
    int m_number;
};

class CGrmDbmJobDestList : public CGrmDbmJob {
public:
    int initJob() __asm__("FUN_0820bc00");
    int setTrip(unsigned char trip, int changeCount, unsigned char first, unsigned char last) __asm__("FUN_0820ba40");

private:
    void setReady(int ready) __asm__("FUN_0820c760");
    int isStartRequired() __asm__("FUN_0820bae4");
    void retryLater() __asm__("FUN_0820bba0");

    CDestinationTour m_tour;
    const SStartDestination *m_start;
    int m_isTripSet;
    unsigned char m_trip;
    int m_changeCount;
    unsigned char m_first;
    unsigned char m_last;
};

int CGrmDbmJobDestList::setTrip(unsigned char trip, int changeCount, unsigned char first, unsigned char last)
{
    m_trip = trip;
    m_isTripSet = 1;
    m_changeCount = changeCount;
    m_first = first;
    m_last = last;
    return 1;
}

int CGrmDbmJobDestList::initJob()
{
    setReady(0);
    int isInitialised = 0;
    if (m_isTripSet) {
        CDestinationTour *tour = &m_tour;
        STripInfo trip;
        tour->init();
        if (readTrip(m_trip, &trip) == 0) {
            if (m_changeCount != trip.m_changeCount) {
                navTrace(grmErrorTrace, s_tripChanged);
            } else if (trip.isActive() && isTripIndex(m_first, trip.m_segmentCount) &&
                       isTripIndex(m_last, trip.m_segmentCount) && m_first <= m_last) {
                setReady(1);
                do {
                    if (m_first == 0) {
                        if (!isStartRequired())
                            break;
                        if (storeCurrentPosition(m_trip, m_start->m_number)) {
                            tour->add(m_start->m_number);
                        } else {
                            retryLater();
                            break;
                        }
                    }
                    for (unsigned char i = m_first; i <= m_last; i++)
                        tour->add(trip.m_segments[i].m_destination);
                    isInitialised = 1;
                } while (0);
            }
        }
    }
    return isInitialised;
}
