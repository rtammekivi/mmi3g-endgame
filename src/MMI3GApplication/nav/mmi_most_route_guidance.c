/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiMostOrder.h"

typedef struct SMostStart {
    int m_0[4];
    int m_state;
    STmcPosition m_position;
    int m_segment;
} SMostStart;

typedef struct SMostRoute {
    int m_0[17];
    unsigned short m_serial;
    int m_trip;
    int m_segment;
    int m_flags;
    int m_84;
} SMostRoute;

typedef struct SMostBasket {
    unsigned short m_serial;
    int m_kind;
    int m_value;
    int m_12;
} SMostBasket;

enum { START_KNOWN = 2, ATTEMPTS = 50, GUIDANCE_BASKET = 5, BASKET_ROUTE = 100, BASKET_JAM = 105 };

extern short basketSerial __asm__("d_09a605a0");
extern short stopSerial __asm__("d_09a60598");
extern unsigned waitingAmount __asm__("d_09a6059c");
extern const char s_cannotStop[] __asm__("s_09a21b28");
extern const char s_stopped[] __asm__("s_09a21b44");
extern const char s_context[] __asm__("s_09a21b60");
extern const char s_file[] __asm__("s_09a21b6c");
extern const char s_jam[] __asm__("s_09a21bd0");
extern const char s_calculation[] __asm__("s_09a21c64");
extern const char s_started[] __asm__("s_09a21c78");
extern const char s_updatePage[] __asm__("s_09a21c80");
extern const char s_watchPage[] __asm__("s_09a21c8c");

int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
int readCurrentPosition(int *segment, STmcPosition *position, int caller, int timeout) __asm__("FUN_08eabf00");
int stopGuidance(void) __asm__("FUN_081fcd30");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
void mostSendTripInfo(SMostOwner *owner, int first, int second, int third, int fourth) __asm__("FUN_08ef5dd8");
int writeBasket(int basket, const void *data, unsigned size) __asm__("FUN_08e82b04");
int updateRouteLines(int mode) __asm__("FUN_08ed22d4");
int stopTimer(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_0938d0a4");
int startTimer(SMostOwner *owner, SMostEvent *event, const char *name, int time, int value) __asm__("FUN_0938d140");
int mostSendRouteInfo(SMostOwner *owner) __asm__("FUN_0939a940");

int mostReadStart(const SMostStart *start, int *segment, STmcPosition *position) __asm__("FUN_0939a608");
unsigned short nextBasketSerial(void) __asm__("FUN_0939a678");
int mostStopGuidance(void) __asm__("FUN_0939a814");
int mostSetJam(SMostOwner *owner, SMostRoute *route, int length) __asm__("FUN_0939a88c");
int mostUpdateRouteInfo(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939ab5c");

int mostReadStart(const SMostStart *start, int *segment, STmcPosition *position)
{
    if (start->m_state == START_KNOWN && (start->m_position.m_x || start->m_position.m_y)) {
        if (position)
            *position = start->m_position;
        if (segment)
            *segment = start->m_segment;
        return 3;
    }
    return readCurrentPosition(segment, position, 0, 50);
}

unsigned short nextBasketSerial(void)
{
    basketSerial++;
    if (basketSerial < 0)
        basketSerial = 0;
    return basketSerial;
}

int mostStopGuidance(void)
{
    int attempts = 0;
    int serial;
    do {
        attempts++;
        serial = stopGuidance();
        navSleep(2);
    } while (serial < 0 && attempts < ATTEMPTS);
    if (serial < 0) {
        navTrace(&mostWarning, s_cannotStop);
        return -1;
    }
    navTrace(&mostInfo, s_stopped, attempts);
    stopSerial = serial;
    return 0;
}

int mostSetJam(SMostOwner *owner, SMostRoute *route, int length)
{
    SMostBasket basket;
    if (!route)
        assertFailed(s_context, s_file, 0, 1021);
    route->m_flags |= 2;
    mostSendTripInfo(owner, route->m_trip, route->m_flags, route->m_segment, route->m_84);
    basket.m_serial = route->m_serial = nextBasketSerial();
    navTrace(&mostInfo, s_jam, length);
    if (length > 0) {
        basket.m_kind = BASKET_JAM;
        basket.m_value = length * 10;
    } else {
        basket.m_kind = BASKET_ROUTE;
        basket.m_value = 0;
    }
    writeBasket(GUIDANCE_BASKET, &basket, sizeof(basket));
    return 0;
}

int mostUpdateRouteInfo(SMostOwner *owner, SMostEvent *event)
{
    int state = updateRouteLines(1);
    if (state) {
        navTrace(&mostInfo, s_calculation, s_started);
        stopTimer(owner, event, s_updatePage);
        startTimer(owner, event, s_watchPage, 100, 0);
    } else if (++waitingAmount >= mostGlobals.m_40) {
        waitingAmount = 0;
        mostSendRouteInfo(owner);
    }
    return 0;
}
