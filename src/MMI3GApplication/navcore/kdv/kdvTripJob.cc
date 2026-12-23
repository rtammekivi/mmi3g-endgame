/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-regmove */
#include "kdvTrips.h"
#include "kdvTrace.h"

void setTripJob(unsigned trip, int job)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 560, trip);
    } else if (isTripValid(trip)) {
        lockMutex(&tripMutex);
        SKdvTrip *current = &kdvData()->m_trips[trip];
        current->m_job = job;
        unlockMutex(&tripMutex);
    }
}

int tripJob(unsigned trip)
{
    int job = -1;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 581, trip);
        return -1;
    }
    if (isTripValid(trip)) {
        lockMutex(&tripMutex);
        const SKdvTrip *current = &kdvData()->m_trips[trip];
        job = current->m_job;
        unlockMutex(&tripMutex);
    }
    return job;
}
