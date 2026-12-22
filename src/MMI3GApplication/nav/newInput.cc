/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

extern "C" void *memset(void *d, int c, unsigned int n) __asm__("FUN_0804b7cc");

struct SRouteBasket {
    int m_0;
    int m_order;
    int m_id;
    char m_12;
    char m_isTour;
    char m_isTargetPending;
    char m_isAlternative;
    char m_isTest;
    char m_mode;
    char m_guidance;
    char m_19;
    int m_target;
};

struct SGuidanceOptions;
struct SOptions;

extern STraceChannel traceInput __asm__("d_09cb7b64");
extern int newestTrip __asm__("d_09cb88b8");
extern char newestPart __asm__("d_09cb88b5");
extern char inputError __asm__("d_09cb8f04");
extern int currentTrip __asm__("d_09cb8f00");
extern int lastTrip __asm__("d_09cb8910");
extern SRouteBasket routeBasket __asm__("d_09cb8ee8");
extern short isBasketRead __asm__("d_09cb8ee4");
extern int isRequestIgnored __asm__("d_09cb86f4");
extern short ignoredState __asm__("d_09cb8ee2");
extern char isTour __asm__("d_09cb88be");
extern int isTargetPending __asm__("d_09cb8edc");
extern char isTestRoute __asm__("d_09cb86f1");
extern short routeMode __asm__("d_09cb8ee0");

extern const char s_newTrip[] __asm__("s_09465ed0");
extern const char s_readFailed[] __asm__("s_09465f34");
extern const char s_sameTrip[] __asm__("s_09465f60");
extern const char s_newInput[] __asm__("s_09465fb0");
extern const char s_stop[] __asm__("s_09466000");
extern const char s_wrongOrder[] __asm__("s_0946601c");

int readTrip(int *trip, char *part) __asm__("FUN_082b20b4");
int kdv_get_fahrt_id() __asm__("FUN_08ed611c");
int isBasketChanged() __asm__("FUN_082acd64");
int readBasket(SRouteBasket *basket) __asm__("FUN_082acd20");
int isCdRequested() __asm__("FUN_082acf30");
int requestState() __asm__("FUN_082b81c0");
SOptions *updateOptions() __asm__("FUN_0829a3ec");
void setAlternative(SOptions *options, int isAlternative) __asm__("FUN_082991b8");
void setTarget(int target) __asm__("FUN_082cbeac");
SGuidanceOptions *currentOptions() __asm__("FUN_0829ab84");
int setGuidanceOption(SGuidanceOptions *options, int option, signed char value) __asm__("FUN_0829ac30");
int test_zf_new_input(void *loop, int isForced) __asm__("FUN_082b8d4c");

int test_zf_new_input(void *loop, int isForced)
{
    int error = readTrip(&newestTrip, &newestPart);
    if (error >= 0)
        inputError = error;
    int trip = kdv_get_fahrt_id();
    if (trip != currentTrip) {
        rgTrace(&traceInfo, s_newTrip, trip, lastTrip, currentTrip, routeBasket.m_isTour, routeBasket.m_isAlternative, routeBasket.m_isTargetPending,
                routeBasket.m_isTest, routeBasket.m_mode, routeBasket.m_guidance);
        currentTrip = trip;
    }
    if (isForced && !isBasketChanged())
        return 0;
    memset(&routeBasket, 0, sizeof(routeBasket));
    if (readBasket(&routeBasket) < 0) {
        if (isBasketRead | isForced)
            rgTrace(&traceInput, s_readFailed);
        routeBasket.m_order = 0;
    } else {
        isBasketRead = 1;
    }
    if (routeBasket.m_order == 11) {
        int id = routeBasket.m_id;
        if (isCdRequested() && id == currentTrip) {
            isRequestIgnored = 1;
            rgTrace(&traceInfo, s_sameTrip, id);
            ignoredState = requestState();
            return 0;
        }
        if (id != currentTrip) {
            rgTrace(&traceInfo, s_newInput, id, lastTrip, currentTrip, routeBasket.m_isTour, routeBasket.m_isAlternative, routeBasket.m_isTargetPending,
                    routeBasket.m_isTest, routeBasket.m_mode, routeBasket.m_guidance, routeBasket.m_target);
            currentTrip = id;
        }
        isTour = routeBasket.m_isTour;
        setAlternative(updateOptions(), routeBasket.m_isAlternative != 0);
        isTargetPending = routeBasket.m_isTargetPending != 0;
        setTarget(routeBasket.m_target);
        isTestRoute = routeBasket.m_isTest;
        routeMode = routeBasket.m_mode;
        setGuidanceOption(currentOptions(), 2, routeBasket.m_guidance);
        return 2;
    } else if (!routeBasket.m_order) {
        rgTrace(&traceInfo, s_stop);
        return 1;
    } else {
        rgTrace(&traceSpeech, s_wrongOrder, routeBasket.m_order);
        return 1;
    }
}
