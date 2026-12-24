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
    int m_id;
    int m_4;
    int m_8;
    int m_handle;
    int m_16;
    STmcPosition m_position;
    int m_32;
    int m_36;
    short m_40;
    STmcPosition m_startPosition;
    short m_56;
    short m_58;
    short m_isStarted;
    int m_options;
    unsigned short m_serial;
    int m_trip;
    int m_segment;
    int m_flags;
    int m_84;
    char m_88;
    char m_89;
    short m_90;
    int m_92;
} SMostRoute;

typedef struct SMostBasket {
    unsigned short m_serial;
    int m_kind;
    int m_value;
    int m_12;
} SMostBasket;

enum { START_KNOWN = 2, ATTEMPTS = 50, GUIDANCE_BASKET = 5, BASKET_ROUTE = 100, BASKET_JAM = 105 };
enum ERouteChange { CHANGED_INFORMATION = 1, REMOVED_DETAIL, ADDED_DETAIL, CHANGED_ROUTE };

extern short basketSerial __asm__("d_09a605a0");
extern short stopSerial __asm__("d_09a60598");
extern unsigned waitingAmount __asm__("d_09a6059c");
extern short pendingChanges __asm__("d_09da0cf8");
extern const char s_active[] __asm__("s_09a21ae0");
extern const char s_inactive[] __asm__("s_09a21ae4");
extern const char s_predefined[] __asm__("s_09a21ae8");
extern const char s_coloured[] __asm__("s_09a21b08");
extern const char s_cannotStop[] __asm__("s_09a21b28");
extern const char s_stopped[] __asm__("s_09a21b44");
extern const char s_context[] __asm__("s_09a21b60");
extern const char s_file[] __asm__("s_09a21b6c");
extern const char s_jam[] __asm__("s_09a21bd0");
extern const char s_eventAmount[] __asm__("s_09a21be0");
extern const char s_newRoute[] __asm__("s_09a21bf4");
extern const char s_event[] __asm__("s_09a21c04");
extern const char s_addedDetail[] __asm__("s_09a21c14");
extern const char s_removedDetail[] __asm__("s_09a21c2c");
extern const char s_changedInformation[] __asm__("s_09a21c48");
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
SMostRoute *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
int readUsage(int number, int *usage) __asm__("FUN_08ecc86c");
int loadColouredLists(void) __asm__("FUN_08ef7320");
int journeyId(void) __asm__("FUN_08ed611c");
int linkDestinations(int from, int to, int option) __asm__("FUN_08ed099c");
int currentTripIndex(void) __asm__("FUN_08ed1008");
int currentTrip(void) __asm__("FUN_08ed0fb8");
int segmentCount(int trip) __asm__("FUN_08ed1098");
void startGuidance(unsigned short handle, unsigned char segment, unsigned short mode) __asm__("FUN_081fccf0");
unsigned takeChanges(short *added, short *removed, short *unread) __asm__("FUN_08ed2c64");
int getRouteLineRange(short *count, short *first) __asm__("FUN_08ed2080");
void mostSendAnswer(SMostOwner *owner, int first, int second) __asm__("FUN_08ef6298");

int mostReadStart(const SMostStart *start, int *segment, STmcPosition *position) __asm__("FUN_0939a608");
unsigned short nextBasketSerial(void) __asm__("FUN_0939a678");
void mostStartGuidance(SMostOwner *owner, SMostEvent *event, int options) __asm__("FUN_0939a6a0");
int mostStopGuidance(void) __asm__("FUN_0939a814");
int mostSetJam(SMostOwner *owner, SMostRoute *route, int length) __asm__("FUN_0939a88c");
int mostSendRouteInfo(SMostOwner *owner) __asm__("FUN_0939a940");
int mostInitRoute(SMostOwner *owner, SMostEvent *event, int isNew) __asm__("FUN_0939aa8c");
int mostUpdateRouteInfo(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939ab5c");

static inline int isInformationChanged(unsigned changes)
{
    return (changes >> CHANGED_INFORMATION) & 1;
}

static inline int isDetailRemoved(unsigned changes)
{
    return (changes >> REMOVED_DETAIL) & 1;
}

static inline int isDetailAdded(unsigned changes)
{
    return (changes >> ADDED_DETAIL) & 1;
}

static inline int isRouteChanged(unsigned changes)
{
    return (changes >> CHANGED_ROUTE) & 1;
}

static inline int isDemo(unsigned options)
{
    return (options >> 1) & 1;
}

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

void mostStartGuidance(SMostOwner *owner, SMostEvent *event, int options)
{
    int usage;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    int isPredefined = 0;
    int isKnown = route->m_16 != 0;
    if (!readUsage(4, &usage))
        isPredefined = usage == 3;
    navTrace(&mostInfo, s_predefined, isPredefined ? s_active : s_inactive);
    if (options != -1) {
        if (!loadColouredLists())
            navTrace(&mostInfo, s_coloured);
        if (mostGlobals.m_memory->m_434664 != journeyId()) {
            options &= ~1;
            mostGlobals.m_memory->m_434664 = journeyId();
        }
        linkDestinations(-2, -2, -1);
        route->m_options = options;
    } else {
        options = route->m_options;
    }
    int mode;
    mostGlobals.m_memory->m_434640 = mostGlobals.m_memory->m_state;
    mode = 0;
    if (options & 1)
        mode = 1;
    if (isKnown)
        mode |= 2;
    if (currentTripIndex() < segmentCount(currentTrip()) - 1)
        mode |= 4;
    if (isDemo(options))
        mode |= 8;
    if (isPredefined)
        mode |= 16;
    startGuidance(route->m_handle, currentTripIndex(), mode);
    route->m_isStarted = 1;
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

int mostSendRouteInfo(SMostOwner *owner)
{
    short count;
    if (owner) {
        int answer = 0;
        unsigned changes = takeChanges(0, 0, 0);
        if (isRouteChanged(changes) || isRouteChanged(pendingChanges)) {
            getRouteLineRange(&count, 0);
            if (count > 0) {
                navTrace(&mostInfo, s_eventAmount, s_newRoute, count);
                pendingChanges &= ~(1 << CHANGED_ROUTE);
                answer = 128;
            } else {
                pendingChanges |= 1 << CHANGED_ROUTE;
            }
        }
        if (isDetailAdded(changes)) {
            navTrace(&mostInfo, s_event, s_addedDetail);
            answer |= 64;
        }
        if (isDetailRemoved(changes)) {
            navTrace(&mostInfo, s_event, s_removedDetail);
            answer |= 64;
        }
        if (isInformationChanged(changes) || isInformationChanged(pendingChanges)) {
            getRouteLineRange(&count, 0);
            if (count > 0) {
                navTrace(&mostInfo, s_eventAmount, s_changedInformation, count);
                answer |= 32;
                pendingChanges &= ~(1 << CHANGED_INFORMATION);
            } else {
                pendingChanges |= 1 << CHANGED_INFORMATION;
            }
        }
        if (answer)
            mostSendAnswer(owner, answer, 1);
    } else {
        pendingChanges = 1 << CHANGED_ROUTE;
    }
    return 0;
}

int mostInitRoute(SMostOwner *owner, SMostEvent *event, int isNew)
{
    SMostContext *context = owner->m_context;
    event->m_size = sizeof(SMostRoute);
    SMostRoute *route = getEventData(event->m_24, sizeof(SMostRoute));
    route->m_startPosition = tmcNoPosition;
    route->m_58 = -1;
    route->m_36 = -1;
    route->m_40 = -1;
    route->m_isStarted = 0;
    route->m_flags = 1;
    route->m_84 = 1;
    route->m_options = 0;
    route->m_trip = 0;
    route->m_segment = 0;
    route->m_88 = 0;
    mostSendRouteInfo(0);
    if (isNew) {
        route->m_id = context->m_order->m_id;
        route->m_4 = 0;
        route->m_90 = 0;
        route->m_8 = 0;
        route->m_89 = 0;
        route->m_handle = context->m_order->m_values[0];
        route->m_92 = -1;
        route->m_position = tmcNoPosition;
        route->m_32 = 0;
        route->m_16 = 0;
    }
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
