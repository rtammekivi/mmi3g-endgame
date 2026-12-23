/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc memmove=0x0804929c */
#include "kdvTrips.h"
#include "kdvTrace.h"

enum { NUMBER_COUNT = 60, FIRST_JOB = 65, JOB_COUNT = 50 };

extern const char s_invalidTarget[] __asm__("s_098a00a0");
extern const char s_invalidViaList[] __asm__("s_098a0128");
extern const char s_invalidOption[] __asm__("s_098a01b4");
extern const char s_tripIsFull[] __asm__("s_098a033c");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" void *memmove(void *to, const void *from, unsigned size);

int findFreeNumbers(int, int *target, int *viaList, int *option)
{
    int i;
    char isUsed[NUMBER_COUNT];
    SKdvData *data = kdvData();
    lockMutex(&tripMutex);
    if (target) {
        *target = -1;
        memset(isUsed, 0, sizeof(isUsed));
        for (int trip = 0; trip < TRIP_COUNT; trip++) {
            const SKdvTrip *current = &data->m_trips[trip];
            for (i = 0; i < current->m_segmentCount; i++) {
                int number = current->m_segments[i].m_target;
                if (isTarget(number, NUMBER_COUNT))
                    isUsed[number] = 1;
                else
                    kdvTrace(&traceKdvError, s_invalidTarget, -1, 721, number, trip, i);
            }
        }
        for (i = 0; i < NUMBER_COUNT; i++)
            if (!isUsed[i]) {
                *target = i;
                break;
            }
    }
    if (viaList) {
        *viaList = -1;
        memset(isUsed, 0, sizeof(isUsed));
        for (int trip = 0; trip < TRIP_COUNT; trip++) {
            const SKdvTrip *current = &data->m_trips[trip];
            for (i = 0; i < current->m_segmentCount; i++) {
                int number = current->m_segments[i].m_viaList;
                if (isViaList(number, NUMBER_COUNT))
                    isUsed[number] = 1;
                else
                    kdvTrace(&traceKdvError, s_invalidViaList, -1, 754, number, trip, i);
            }
        }
        for (i = 0; i < NUMBER_COUNT; i++)
            if (!isUsed[i]) {
                *viaList = i;
                break;
            }
    }
    if (option) {
        *option = -1;
        memset(isUsed, 0, sizeof(isUsed));
        for (int trip = 0; trip < TRIP_COUNT; trip++) {
            const SKdvTrip *current = &data->m_trips[trip];
            for (i = 0; i < current->m_segmentCount; i++) {
                int number = current->m_segments[i].m_navOption;
                if (isOption(number, NUMBER_COUNT))
                    isUsed[number] = 1;
                else
                    kdvTrace(&traceKdvError, s_invalidOption, -1, 787, number, trip, i);
            }
        }
        for (i = 0; i < NUMBER_COUNT; i++)
            if (!isUsed[i]) {
                *option = i;
                break;
            }
    }
    unlockMutex(&tripMutex);
    return 0;
}

int findFreeViaList()
{
    int i;
    char isUsed[NUMBER_COUNT];
    SKdvData *data = kdvData();
    int result = -1;
    lockMutex(&tripMutex);
    memset(isUsed, 0, sizeof(isUsed));
    for (int trip = 0; trip < TRIP_COUNT; trip++) {
        const SKdvTrip *current = &data->m_trips[trip];
        for (i = 0; i < current->m_segmentCount; i++) {
            int number = current->m_segments[i].m_viaList;
            if (isViaList(number, NUMBER_COUNT))
                isUsed[number] = 1;
            else
                kdvTrace(&traceKdvError, s_invalidViaList, -1, 837, number, trip, i);
        }
    }
    for (i = 0; i < NUMBER_COUNT; i++)
        if (!isUsed[i]) {
            result = i;
            break;
        }
    unlockMutex(&tripMutex);
    return result;
}

int findFreeOption()
{
    int i;
    char isUsed[NUMBER_COUNT];
    SKdvData *data = kdvData();
    int result = -1;
    lockMutex(&tripMutex);
    memset(isUsed, 0, sizeof(isUsed));
    for (int trip = 0; trip < TRIP_COUNT; trip++) {
        const SKdvTrip *current = &data->m_trips[trip];
        for (i = 0; i < current->m_segmentCount; i++) {
            int number = current->m_segments[i].m_navOption;
            if (isOption(number, NUMBER_COUNT))
                isUsed[number] = 1;
            else
                kdvTrace(&traceKdvError, s_invalidOption, -1, 886, number, trip, i);
        }
    }
    for (i = 0; i < NUMBER_COUNT; i++)
        if (!isUsed[i]) {
            result = i;
            break;
        }
    unlockMutex(&tripMutex);
    return result;
}

void clearTrip(SKdvTrip *trip)
{
    if (trip) {
        for (int i = 0; (i < trip->m_segmentCount) & (i < SEGMENT_COUNT); i++) {
            int target = trip->m_segments[i].m_target;
            if ((unsigned)(target - FIRST_JOB) < JOB_COUNT)
                releaseJob(target);
        }
        trip->m_segment = -1;
        trip->m_job = -1;
        trip->m_travelledSegment = -1;
        trip->m_segmentCount = 0;
        trip->m_unknown16++;
        trip->m_isValid = 0;
        trip->m_revision++;
    }
}

int insertSegment(unsigned trip, int position, int target, int viaList, int navOption, int value)
{
    int result;
    if (trip >= TRIP_COUNT) {
        kdvTrace(&traceKdvError, s_invalidTrip, -1, 646, trip);
        return -1;
    }
    lockMutex(&tripMutex);
    SKdvTrip *current = &kdvData()->m_trips[trip];
    if (!current) {
        kdvTrace(&traceKdvError, s_noTrip, -1, 955);
        result = -1;
    } else if (position < 0 || position > current->m_segmentCount) {
        kdvTrace(&traceKdvError, s_invalidPosition, -1, 961, position);
        result = -2;
    } else if (current->m_segmentCount >= SEGMENT_COUNT) {
        kdvTrace(&traceKdvError, s_tripIsFull, -1, 967);
        result = -3;
    } else {
        if (current->m_segmentCount < 0)
            current->m_segmentCount = 0;
        if (position < current->m_segmentCount)
            memmove(&current->m_segments[position + 1], &current->m_segments[position],
                    (current->m_segmentCount - position) * sizeof(SKdvTripSegment));
        current->m_segments[position].m_target = target;
        current->m_segments[position].m_viaList = viaList;
        current->m_segments[position].m_navOption = navOption;
        current->m_segments[position].m_unknown12 = value;
        current->m_segmentCount++;
        current->m_segment = -1;
        current->m_travelledSegment = -1;
        result = 0;
    }
    unlockMutex(&tripMutex);
    return result;
}
