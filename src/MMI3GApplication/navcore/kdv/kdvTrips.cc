/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 memmove=0x0804929c */
#include "kdvTrips.h"
#include "kdvTrace.h"

extern const char s_alreadyFree[] __asm__("s_0989fb64");
extern const char s_noCurrentTrip[] __asm__("s_0989fd60");
extern const char s_noTravelledPointer[] __asm__("s_0989fde8");
extern const char s_invalidSegment[] __asm__("s_0989fe78");
extern const char s_getNoTrip[] __asm__("s_0989fef8");
extern const char s_getInvalidPosition[] __asm__("s_0989ff7c");
extern const char s_getInvalidTrip[] __asm__("s_098a0008");
extern const char s_tripIsEmpty[] __asm__("s_098a02bc");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
extern "C" void *memmove(void *to, const void *from, unsigned size);

static inline SKdvTrip *tripOf(SKdvData *data, unsigned trip)
{
    return &data->m_trips[trip];
}

int acquireTrip()
{
    SKdvData *data = kdvData();
    lockMutex(&tripMutex);
    int trip;
    for (trip = 0; trip < TRIP_COUNT; trip++)
        if (!data->m_trips[trip].m_isUsed)
            break;
    if (trip < TRIP_COUNT)
        data->m_trips[trip].m_isUsed = 1;
    else
        trip = -1;
    unlockMutex(&tripMutex);
    return trip;
}

int releaseTrip(unsigned trip)
{
    SKdvData *data = kdvData();
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 148, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    if (!data->m_trips[trip].m_isUsed) {
        kdvTrace(&traceKdvError, s_alreadyFree, -1, 156, trip);
        unlockMutex(&tripMutex);
        return -1;
    }
    data->m_trips[trip].m_isUsed = 0;
    unlockMutex(&tripMutex);
    return 0;
}

int readTrip(unsigned trip, SKdvTrip *target)
{
    if (!target) {
        kdvTrace(&traceKdvError, s_noTrip, -1, 227);
        return -1;
    }
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 233, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    *target = kdvData()->m_trips[trip];
    unlockMutex(&tripMutex);
    return 0;
}

int readCurrentTrip(SKdvTrip *target)
{
    SKdvData *data = kdvData();
    if (!target) {
        kdvTrace(&traceKdvError, s_noTrip, -1, 256);
        return -1;
    }
    int result;
    lockMutex(&tripMutex);
    unsigned trip = data->m_currentTrip;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_noCurrentTrip, -1, 264, trip);
        result = -1;
    } else {
        *target = data->m_trips[trip];
        result = 0;
    }
    unlockMutex(&tripMutex);
    return result;
}

int readTravelledSegment(unsigned trip, int *segment)
{
    SKdvData *data = kdvData();
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 339, trip);
        return -1;
    }
    if (!segment) {
        kdvTrace(&traceKdvWarning, s_noTravelledPointer, -1, 345, trip);
        return 0;
    }
    lockMutex(&tripMutex);
    *segment = data->m_trips[trip].m_travelledSegment;
    unlockMutex(&tripMutex);
    return 0;
}

int startSegment(unsigned trip, int segment, int isActivated)
{
    SKdvData *data = kdvData();
    int result = -1;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 371, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    SKdvTrip *current = &data->m_trips[trip];
    current->m_job = -1;
    if (segment < 0 || segment > current->m_segmentCount) {
        kdvTrace(&traceKdvError, s_invalidSegment, -1, 382, segment);
    } else if (segment == current->m_segmentCount) {
        current->m_segment = -1;
        current->m_travelledSegment = segment - 1;
        data->m_currentTrip = trip;
    } else {
        current->m_segment = segment;
        current->m_travelledSegment = segment - 1;
        data->m_currentTrip = trip;
        if (isActivated) {
            setCurrentTarget(current->m_segments[segment].m_target);
            setCurrentViaList(current->m_segments[segment].m_viaList);
            setCurrentOption(current->m_segments[segment].m_navOption);
        }
        result = 0;
    }
    unlockMutex(&tripMutex);
    return result;
}

int currentSegment()
{
    SKdvData *data = kdvData();
    lockMutex(&tripMutex);
    int segment = data->m_currentTrip;
    if ((unsigned)segment >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 436, segment);
        segment = -1;
    } else {
        const SKdvTrip *current = &data->m_trips[segment];
        segment = current->m_segment;
    }
    unlockMutex(&tripMutex);
    return segment;
}

int segmentCount(unsigned trip)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 459, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    const SKdvTrip *current = &kdvData()->m_trips[trip];
    int count = current->m_segmentCount;
    unlockMutex(&tripMutex);
    return count;
}

int tripRevision(unsigned trip)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 480, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    const SKdvTrip *current = &kdvData()->m_trips[trip];
    int revision = current->m_revision;
    unlockMutex(&tripMutex);
    return revision;
}

void invalidateTrip(unsigned trip)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 522, trip);
        return;
    }
    lockMutex(&tripMutex);
    SKdvTrip *current = &kdvData()->m_trips[trip];
    current->m_unknown16 = 0;
    current->m_isValid = 0;
    current->m_job = -1;
    unlockMutex(&tripMutex);
}

void setTripValid(unsigned trip, int isValid)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 542, trip);
        return;
    }
    lockMutex(&tripMutex);
    SKdvTrip *current = &kdvData()->m_trips[trip];
    int flag;
    if (isValid)
        flag = 1;
    else
        flag = 0;
    current->m_isValid = flag;
    current->m_revision++;
    unlockMutex(&tripMutex);
}

int isTripValid(unsigned trip)
{
    int isValid = 0;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 604, trip);
        return 0;
    }
    lockMutex(&tripMutex);
    SKdvTrip *current = &kdvData()->m_trips[trip];
    if (current->m_isValid && current->m_segmentCount > 0)
        isValid = 1;
    unlockMutex(&tripMutex);
    return isValid;
}

int copySegment(const SKdvTrip *trip, int position, SKdvTripSegment *segment)
{
    if (!trip) {
        kdvTrace(&traceKdvError, s_getNoTrip, -1, 1006);
        return -1;
    }
    if (position < 0 || position > trip->m_segmentCount) {
        kdvTrace(&traceKdvError, s_getInvalidPosition, -1, 1012, position);
        return -2;
    }
    if (segment)
        *segment = trip->m_segments[position];
    return 0;
}

int readSegment(unsigned trip, int position, SKdvTripSegment *segment)
{
    int result = 0;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_getInvalidTrip, -1, 623, trip);
        return -1;
    }
    if (segment) {
        lockMutex(&tripMutex);
        result = copySegment(&kdvData()->m_trips[trip], position, segment);
        unlockMutex(&tripMutex);
    }
    return result;
}

void resetTrip(unsigned trip)
{
    SKdvData *data = kdvData();
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 500, trip);
        return;
    }
    lockMutex(&tripMutex);
    if ((int)trip == data->m_currentTrip)
        data->m_currentTrip = -1;
    clearTrip(&data->m_trips[trip]);
    unlockMutex(&tripMutex);
}

int cutSegment(SKdvTrip *trip, int position, SKdvTripSegment *segment)
{
    if (!trip) {
        kdvTrace(&traceKdvError, s_noTrip, -1, 1036);
        return -1;
    }
    if (position < 0 || position > trip->m_segmentCount) {
        kdvTrace(&traceKdvError, s_invalidPosition, -1, 1042, position);
        return -2;
    }
    if (trip->m_segmentCount <= 0) {
        trip->m_segmentCount = 0;
        kdvTrace(&traceKdvError, s_tripIsEmpty, -1, 1049);
        return -3;
    }
    if (segment)
        *segment = trip->m_segments[position];
    if (position - 1 < trip->m_segmentCount)
        memmove(&trip->m_segments[position], &trip->m_segments[position + 1],
                (trip->m_segmentCount - position - 1) * sizeof(SKdvTripSegment));
    trip->m_segment = -1;
    trip->m_job = -1;
    trip->m_travelledSegment = -1;
    trip->m_segmentCount--;
    return 0;
}

int removeSegment(unsigned trip, int position, SKdvTripSegment *segment)
{
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 671, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    int result = cutSegment(&kdvData()->m_trips[trip], position, segment);
    unlockMutex(&tripMutex);
    return result;
}
