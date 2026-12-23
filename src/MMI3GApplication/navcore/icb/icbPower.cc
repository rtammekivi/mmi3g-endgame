/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: atomic_set_value=0x0804b36c atomic_clr_value=0x08049e6c */
#include "icbMessages.h"

enum { POWER_IDLE, POWER_REQUEST, POWER_WAIT, POWER_LOCAL, POWER_LOCAL_WAIT, POWER_OFF };
enum { POWER_TIMEOUT = 1500, MAX_REQUESTS = 5, MAX_LOCAL_REQUESTS = 1, ALL_USERS = 1933 };
enum { STATUS_SAVED = 2, STATUS_GPS_READY, STATUS_ALL_READY, STATUS_INTERVAL = 100 };

extern int s_powerState __asm__("d_09a5bef4");
extern int s_powerStatus __asm__("d_09a5bef8");
extern unsigned s_powerUsers __asm__("d_09a5befc");
extern short s_powerRequests __asm__("d_09d295fc");
extern int s_powerTime __asm__("d_09d29600");
extern int s_statusTime __asm__("d_09d29604");
extern const char s_sendRequest[] __asm__("s_0989d9a4");
extern const char s_timeout[] __asm__("s_0989d9c4");
extern const char s_requestLocal[] __asm__("s_0989d9dc");
extern const char s_sendLocal[] __asm__("s_0989da00");
extern const char s_poweredDown[] __asm__("s_0989da20");
extern const char s_timeoutLocal[] __asm__("s_0989da5c");
extern const char s_realShutdown[] __asm__("s_0989da78");
extern const char s_systemShutdown[] __asm__("s_0989da9c");
extern const char s_firstRequest[] __asm__("s_0989dac4");
extern const char s_repeatedRequest[] __asm__("s_0989daf4");
extern const char s_cleared[] __asm__("s_0989db30");
extern const char s_userOff[] __asm__("s_0989db60");
extern const char s_saveNobss[] __asm__("s_0989db9c");
extern const char s_allReady[] __asm__("s_0989dbb8");
extern const char s_navReady[] __asm__("s_0989dbcc");
extern const char s_noneReady[] __asm__("s_0989dc04");
extern const char s_gpsReady[] __asm__("s_0989dbe8");

void requestShutdown() __asm__("FUN_08ec993c");
int isNavDown() __asm__("FUN_08ec967c");
void nonFatalError(const char *text) __asm__("FUN_08e8b9ec");
void clearScreen() __asm__("FUN_08e829c4");
void flushTrace() __asm__("FUN_08e82958");
void saveMemory() __asm__("FUN_08e827a8");
int isPowerDownRequested() __asm__("FUN_08ec965c");
void acknowledgePowerDown(unsigned users) __asm__("FUN_08ec969c");

static inline int areEither(int first, int second)
{
    return first | second;
}

void powerDownStep()
{
    lockNav();
    switch (s_powerState) {
    case POWER_REQUEST:
        icbTrace(&traceIcb, s_sendRequest);
        requestShutdown();
        s_powerState = POWER_WAIT;
        s_powerTime = readClock();
        break;
    case POWER_WAIT:
        if (readClock() - s_powerTime > POWER_TIMEOUT) {
            icbTrace(&traceIcb, s_timeout);
            s_powerRequests++;
            if (s_powerRequests < MAX_REQUESTS) {
                s_powerState = POWER_REQUEST;
                s_powerTime = readClock();
            } else {
                icbTrace(&traceIcb, s_requestLocal);
                s_powerState = POWER_LOCAL;
                s_powerRequests = 0;
                s_powerTime = readClock();
            }
        }
        break;
    case POWER_LOCAL:
        icbTrace(&traceIcb, s_sendLocal);
        s_powerState = POWER_LOCAL_WAIT;
        s_powerRequests = 0;
        s_powerTime = readClock();
        requestPowerDown(s_powerTime);
        break;
    case POWER_LOCAL_WAIT:
        if (isNavDown()) {
            icbTrace(&traceIcb, s_poweredDown);
            s_powerState = POWER_OFF;
            s_powerRequests = 0;
            s_powerTime = readClock();
        }
        if (readClock() - s_powerTime > POWER_TIMEOUT) {
            icbTrace(&traceIcb, s_timeoutLocal);
            s_powerRequests++;
            if (s_powerRequests < MAX_LOCAL_REQUESTS) {
                s_powerState = POWER_LOCAL;
                s_powerTime = readClock();
            } else {
                icbTrace(&traceIcb, s_realShutdown);
                s_powerState = POWER_OFF;
                s_powerRequests = 0;
                s_powerTime = readClock();
            }
        }
        break;
    case POWER_OFF:
        icbTrace(&traceIcb, s_realShutdown);
        nonFatalError(s_systemShutdown);
        break;
    }
    unlockNav();
}

void requestPowerDown(int time)
{
    lockNav();
    int isRepeated = isSet(atomic_set_value(&navFlags, FLAG_POWER_DOWN) & FLAG_POWER_DOWN);
    if (!isRepeated) {
        icbTrace(&traceIcb, s_firstRequest);
        s_powerUsers = 0;
        s_powerStatus = 0;
        sendPowerStatus(0, 0, 0);
    } else {
        icbTrace(&traceIcb, s_repeatedRequest);
        sendPowerStatus(0, NO_CHANGE, NO_CHANGE);
    }
    unlockNav();
}

void cancelPowerDown(int time)
{
    lockNav();
    if (isSet(atomic_clr_value(&navFlags, FLAG_POWER_DOWN) & FLAG_POWER_DOWN))
        icbTrace(&traceIcb, s_cleared, time);
    unlockNav();
    clearScreen();
}

int isPowerDownRequested()
{
    return powerDownState(FLAG_POWER_DOWN) != 0;
}

void acknowledgePowerDown(unsigned users)
{
    lockNav();
    if ((s_powerUsers & users) != users) {
        s_powerUsers |= users;
        icbTrace(&traceIcb, s_userOff, users, s_powerUsers, ALL_USERS, ALL_USERS);
    }
    unlockNav();
}

void powerStatusStep()
{
    if (!powerDownState(FLAG_POWER_DOWN))
        return;
    lockNav();
    int status = (s_powerUsers & ALL_USERS) == ALL_USERS ? STATUS_ALL_READY : STATUS_GPS_READY;
    unlockNav();
    int now = readClock();
    if (s_powerStatus != status) {
        if (areEither(status == STATUS_ALL_READY, status == STATUS_SAVED)) {
            flushTrace();
            icbTrace(&traceIcb, s_saveNobss);
            saveMemory();
        }
    }
    if (s_powerStatus != status || now - s_statusTime >= STATUS_INTERVAL) {
        switch (status) {
        case STATUS_ALL_READY:
            icbTrace(&traceIcb, s_allReady);
            sendPowerStatus(0, 1, 1);
            break;
        case STATUS_SAVED:
            icbTrace(&traceIcb, s_navReady);
            sendPowerStatus(0, 1, 0);
            break;
        case STATUS_GPS_READY:
            icbTrace(&traceIcb, s_gpsReady);
            sendPowerStatus(0, 0, 1);
            break;
        case 0:
        case 1:
            icbTrace(&traceIcb, s_noneReady);
            sendPowerStatus(0, 0, 0);
            break;
        }
        s_powerStatus = status;
        s_statusTime = now;
    }
}
