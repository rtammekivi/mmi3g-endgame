/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */

struct CRouteWay;
struct CWayListener;
struct SEventLog;

extern SEventLog *tmcLog __asm__("d_09874e68");

extern const char s_calcStart[] __asm__("s_0945fc54");
extern const char s_newWayError[] __asm__("s_0945fc6c");
extern const char s_oldWayError[] __asm__("s_0945fc98");
extern const char s_emptyWay[] __asm__("s_0945fcc4");
extern const char s_noListener[] __asm__("s_0945fcf0");
extern const char s_calcEnd[] __asm__("s_0945fd1c");

void logEvent(SEventLog *log, const char *text) __asm__("FUN_08e89ac0");
int isEmptyWay(CRouteWay *way) __asm__("FUN_08ecc628");
CWayListener *wayListener() __asm__("FUN_082bbd44");
int hasListener(CWayListener *listener) __asm__("FUN_082bbee8");
int prepareWay(CRouteWay *way, int part) __asm__("FUN_08ecccc0");
int calcNewWay(CWayListener *listener, CRouteWay *way) __asm__("FUN_082bbecc");
int calcOldWay(CWayListener *listener) __asm__("FUN_082bbeb0");

int calcTmcWays(CRouteWay *way) __asm__("FUN_082a189c");

int calcTmcWays(CRouteWay *way)
{
    logEvent(tmcLog, s_calcStart);
    if (!way)
        return -1;
    if (!isEmptyWay(way) && hasListener(wayListener())) {
        prepareWay(way, 0);
        if (!calcNewWay(wayListener(), way))
            logEvent(tmcLog, s_newWayError);
        if (!calcOldWay(wayListener()))
            logEvent(tmcLog, s_oldWayError);
    } else {
        if (isEmptyWay(way))
            logEvent(tmcLog, s_emptyWay);
        if (!hasListener(wayListener()))
            logEvent(tmcLog, s_noListener);
    }
    logEvent(tmcLog, s_calcEnd);
    return 0;
}
