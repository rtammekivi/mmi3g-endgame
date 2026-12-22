/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SRouteWay;
struct SScoutState;

typedef void (*ScoutHandler)();

struct SDatabaseInfo {
    int isLoaded() const { return (m_flags >> 1) & 1; }

    int m_0[91];
    unsigned short m_flags;
};

struct SGuidanceOptions;

extern int wayVersion __asm__("d_09cb86ac");
extern SScoutState scoutState __asm__("d_09cb88a4");
extern char isWayChanged __asm__("d_09cb8703");
extern signed char isInitialized __asm__("d_09cb88be");

extern const char s_optimize[] __asm__("s_09464ccc");
extern const char s_load[] __asm__("s_09464cdc");
extern const char s_prepare[] __asm__("s_09464ce8");
extern const char s_scenic[] __asm__("s_0945df34");

int stopWay(int way, int mode) __asm__("FUN_082cc320");
int dataVersion() __asm__("FUN_082b6b38");
SRouteWay *routeWay(int kind) __asm__("FUN_08ecfe04");
int optimizeWay(SRouteWay *way, int count, SRouteWay *target, ScoutHandler handler, SScoutState *state) __asm__("FUN_08ebd14c");
int loadWay(SRouteWay *way, SRouteWay *target, ScoutHandler handler, SScoutState *state) __asm__("FUN_08ebd174");
void scoutBroken() __asm__("FUN_08e85b10");
void startZf(const char *cause) __asm__("FUN_082b6768");
void prepare_full_zf(const char *cause, int count) __asm__("FUN_082b6d1c");

int updateOptions() __asm__("FUN_0829a3ec");
int isRouteLocked() __asm__("FUN_082cbf18");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int isScenicRoute(SGuidanceOptions *options) __asm__("FUN_0829ad00");
SDatabaseInfo *databaseInfo() __asm__("FUN_082b6b80");
int isDatabaseReady() __asm__("FUN_082b6670");
void setFullScout(int isAllowed) __asm__("FUN_0829d624");
void chooseScoutMode(int isForced, int *mode) __asm__("FUN_0829d660");

void prepare_full_zf(const char *cause, int count)
{
    stopWay(3, 1);
    wayVersion = dataVersion();
    if (count > 0) {
        optimizeWay(routeWay(1), count, routeWay(2), scoutBroken, &scoutState);
        if (!cause)
            cause = s_optimize;
    } else {
        count = 0;
        loadWay(routeWay(1), routeWay(2), scoutBroken, &scoutState);
        if (!cause)
            cause = s_load;
    }
    startZf(cause);
    rgTrace(&traceDebug, s_prepare, cause, count, wayVersion);
    isWayChanged = 0;
}

void chooseScoutMode(int isForced, int *mode)
{
    updateOptions();
    if (isRouteLocked()) {
        *mode = 0;
    } else if (isScenicRoute(currentOptions())) {
        rgTrace(&traceInfo, s_scenic);
        *mode = 1;
        setFullScout(0);
    } else {
        if (isInitialized) {
            if (!isForced) {
                if (databaseInfo()->isLoaded() && isDatabaseReady())
                    *mode = 1;
                else
                    *mode = 3;
                return;
            }
        }
        *mode = 3;
        setFullScout(1);
    }
}
