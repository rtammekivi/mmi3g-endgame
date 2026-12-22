/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN9CNavPointC1Ev=0x082c30d4 */
#include "CRGRouteList.h"
#include "CRGSegInfo.h"
#include "rgTrace.h"

struct SDatabaseManager {
    int m_0[56];
    int m_job;
};

struct SWayMemory;

extern SNavPoint routeStart __asm__("d_09cb88dc");
extern int startTwid __asm__("d_09cafe68");
extern char startDirection __asm__("d_09cafe64");

extern const char s_tileBorder[] __asm__("s_094660ec");
extern const char s_requestStart[] __asm__("s_09466120");
extern const char s_initError[] __asm__("s_09466144");
extern const char s_newWay[] __asm__("s_09466160");
extern const char s_noSegment[] __asm__("s_0945e048");
extern const char s_offroad[] __asm__("s_0945e060");
extern const char s_waiting[] __asm__("s_09466248");
extern const char s_powerUp[] __asm__("s_09466260");

CRGRouteList *routeList() __asm__("FUN_0829908c");
int isNoPoint(const SNavPoint *point) __asm__("FUN_082990e0");
int initWayCache(CRGRouteList *list) __asm__("FUN_08298e0c");
SDatabaseManager *databaseManager() __asm__("FUN_082b6af0");
void requestDatabase(int kind) __asm__("FUN_082b6c0c");
void resetWay() __asm__("FUN_082b7fbc");
void traceMost(const char *cause) __asm__("FUN_082b527c");
void traceRoute(CRGRouteList *list) __asm__("FUN_08297750");
int initWay() __asm__("FUN_082b931c");

void *currentTarget() __asm__("FUN_082cbf8c");
int readTarget(void *source, CNavPoint *point) __asm__("FUN_082cc0e8");
void projectPoint(SNavPoint *point, const char *segment, const void *position) __asm__("FUN_082c322c");
void leaveRoute() __asm__("FUN_082b41e8");
void setNewPhase(int phase) __asm__("FUN_0829c21c");
int startOffroad() __asm__("FUN_0829d978");

int isPowerDown() __asm__("FUN_08ec965c");
void raisePriority(int priority) __asm__("FUN_08ec969c");
SWayMemory *wayMemory() __asm__("FUN_082d1f84");
int saveWayMemory(SWayMemory *memory) __asm__("FUN_082d1fc8");
void waitTicks(int ticks) __asm__("FUN_082ad030");
void waitForPower() __asm__("FUN_082b9608");

int initWay()
{
    int result = initWayCache(routeList());
    if (result == -23) {
        rgTrace(&traceInfo, s_tileBorder);
        if (!databaseManager()->m_job) {
            rgTrace(&traceInfo, s_requestStart);
            requestDatabase(2);
        }
    } else if (result) {
        rgTrace(&traceSpeech, s_initError, result);
        return -11;
    }
    resetWay();
    traceMost(s_newWay);
    traceRoute(routeList());
    return 0;
}

int startOffroad()
{
    CNavPoint target;
    SSegmentAnswer answer;
    readTarget(currentTarget(), &target);
    if (isNoPoint(&target)) {
        if (querySegment(startTwid, startDirection, &answer)) {
            rgTrace(&traceInfo, s_noSegment, startTwid);
            return 0;
        }
        projectPoint(&target, answer.m_0, answer.m_query.m_4);
        routeStart = target;
    }
    rgTrace(&traceInfo, s_offroad);
    leaveRoute();
    setNewPhase(3);
    return 1;
}

void waitForPower()
{
    if (isPowerDown()) {
        saveWayMemory(wayMemory());
        raisePriority(64);
        short count = 0;
        do {
            if (count % 10 == 0)
                rgTrace(&traceInfo, s_waiting);
            count++;
            waitTicks(100);
        } while (isPowerDown());
        rgTrace(&traceInfo, s_powerUp);
    }
}
