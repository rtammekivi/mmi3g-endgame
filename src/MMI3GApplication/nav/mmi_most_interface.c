/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

typedef struct SMostUpdateEvent {
    int m_0[11];
} SMostUpdateEvent;

enum { TRIPS = 8 };

extern const char s_interfaceLine[] __asm__("s_09a1fa98");

int handleEvent(void *owner, SMostUpdateEvent *event) __asm__("FUN_0938d6f0");
int waitForOrder(void *owner, void *request, SMostUpdateEvent *event) __asm__("FUN_0939e16c");
void resetTrip(unsigned trip) __asm__("FUN_08ed1ac4");
void setTripValid(unsigned trip, int isValid) __asm__("FUN_08ed1240");
void stopGuidance(void) __asm__("FUN_08ef3378");

int mostHandleOrder(void *request) __asm__("FUN_09393f04");
int mostDeleteTrip(int number, int hasEntries) __asm__("FUN_09393f60");

int mostHandleOrder(void *request)
{
    SMostUpdateEvent event;
    if (!request) {
        navTrace(&mostError, s_interfaceLine, 31, -1);
        return -1;
    }
    if (!waitForOrder(mostGlobals.m_owner, request, &event))
        handleEvent(mostGlobals.m_owner, &event);
    return 0;
}

int mostDeleteTrip(int number, int hasEntries)
{
    stopGuidance();
    unsigned trip = (unsigned char)number - 1;
    if (trip < TRIPS) {
        mostResetTrip(&mostGlobals.m_memory->m_trips[trip], hasEntries);
        int amount = 0;
        resetTrip(trip);
        mostGlobals.m_memory->m_tripStates[trip] = 0;
        setTripValid(trip, 0);
        for (int i = 0; i < TRIPS; i++) {
            if (mostGlobals.m_memory->m_tripStates[i] == 1)
                amount++;
        }
        mostGlobals.m_memory->m_434628 = amount;
    }
    return 0;
}
