/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
typedef struct {
    int m_twid;
    int m_end[3];
    unsigned int m_attributes;
    unsigned int m_restrictions;
    char m_24[20];
    int m_length;
    int m_48;
    short m_heading;
    signed char m_direction;
    char m_55;
} SSegmentPart;

typedef struct {
    int m_start[3];
    SSegmentPart m_part;
    short m_count;
    SSegmentPart m_parts[12];
} SCrossing;

typedef struct {
    int m_0;
    int m_state;
    int m_offset;
} SRouteBasket;

typedef struct SRouteList SRouteList;
typedef struct SWorkBasket SWorkBasket;
typedef struct STraceChannel STraceChannel;

extern STraceChannel traceDebug __asm__("d_09cb7b34");
extern STraceChannel traceInfo __asm__("d_09cb7b44");
extern STraceChannel traceWarning __asm__("d_09cb7b84");
extern const char isJamEndKept __asm__("d_098749b1");
extern SRouteBasket jamBasket __asm__("d_09cb7e54");
extern int currentElement __asm__("d_09cafe60");
extern SWorkBasket routeWork __asm__("d_09cb0424");
extern char isJamChanged __asm__("d_09cb88b4");
extern int lastJam __asm__("d_09cb86f8");
extern const signed char roadKindLimits[] __asm__("d_094637bc");

extern const char s_remember[] __asm__("s_09463300");
extern const char s_block[] __asm__("s_09463338");
extern const char s_full[] __asm__("s_0946337c");
extern const char s_crossing[] __asm__("s_094633c4");
extern const char s_isAtEnd[] __asm__("s_09463404");
extern const char s_blockRemembered[] __asm__("s_09463448");
extern const char s_worked[] __asm__("s_09463490");
extern const char s_restArea[] __asm__("s_094634e0");
extern const char s_isTarget1[] __asm__("s_09463524");
extern const char s_noAlternative[] __asm__("s_0946355c");
extern const char s_treeError[] __asm__("s_094635a4");
extern const char s_overrun2[] __asm__("s_094635e8");
extern const char s_isTarget2[] __asm__("s_09463628");
extern const char s_overrun3[] __asm__("s_09463660");
extern const char s_isTarget3[] __asm__("s_094636a0");
extern const char s_reverseTreeError[] __asm__("s_094636d8");
extern const char s_overrun1[] __asm__("s_0946371c");
extern const char s_lastBlocked[] __asm__("s_0946375c");
extern const char s_caller[] __asm__("s_094637b4");

void rgTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
int readCrossing(int twid, int direction, SCrossing *crossing) __asm__("FUN_0829bc30");
SRouteList *routeList() __asm__("FUN_0829908c");
int readAhead(SRouteList *list, int position, int index) __asm__("FUN_08297534");
int isEnd(SRouteList *list, int index) __asm__("FUN_08298d18");
int offsetOf(SRouteList *list, int index) __asm__("FUN_0829899c");
int lengthOf(SRouteList *list, int index) __asm__("FUN_08298a14");
void readWay(SRouteList *list, int index, int *twid, signed char *isForward) __asm__("FUN_08298a90");
int isTurn(SRouteList *list, int index) __asm__("FUN_08298714");
int isJunction(SRouteList *list, int index) __asm__("FUN_0829857c");
int elementId(SRouteList *list, int index) __asm__("FUN_08298b58");
int kindOf(SRouteList *list, int index) __asm__("FUN_08298ae0");
int streetId(SRouteList *list, int index) __asm__("FUN_08298b18");
int hasDynaps(SWorkBasket *basket) __asm__("FUN_0829d4fc");
int blockTwid(int list, int twid, int force) __asm__("FUN_082a1f38");
int clearClosure(int list) __asm__("FUN_082a20e4");
void setJamEnd(int position, int offset) __asm__("FUN_082b216c");
int drivenDistance() __asm__("FUN_0829d4bc");
int currentTimestamp() __asm__("FUN_082b18d8");
void setDynapsTimer(int active) __asm__("FUN_082b1938");
void stopScout(int mode) __asm__("FUN_082a2c7c");
void resetScout(const char *caller) __asm__("FUN_082a2c64");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void startScout() __asm__("FUN_082a67b4");
void blockJam(int current, int distance, int *blockedDistance) __asm__("FUN_082b21ec");

#define BLOCK_ELEMENT(index, text) \
    if (!count || index > lastBlocked) \
        lastBlocked = index; \
    blockTwid(0, elementId(routeList(), index), 1); \
    count++; \
    do { int kind = kindOf(routeList(), index); rgTrace(&traceDebug, text, streetId(routeList(), index), kind); } while (0)

#define ROAD_KIND(part) ((part)->m_attributes & 7)
#define IS_ROAD(part) ((part)->m_attributes & 0x80000000)
#define IS_CONNECTED(part) ((part)->m_attributes & 0x8000)
#define ROAD_DIRECTION(part) (((part)->m_attributes >> 3) & 3)

static inline void restartDynaps()
{
    int isActive = 0;
    if (currentTimestamp() && hasDynaps(&routeWork))
        isActive = 1;
    setDynapsTimer(isActive);
}

void blockJam(int current, int distance, int *blockedDistance)
{
    if (isJamEndKept)
        setJamEnd(0, 0);
    switch (jamBasket.m_state) {
    case 105: {
        int offset = jamBasket.m_offset;
        int index;
        int length;
        signed char direction;
        SCrossing crossing;
        int twid;
        short i;
        int remembered;
        int check;
        int lastBlocked;
        int end;
        short count;
        int isFirst;
        int isFound;
        int isBack;
        int limit;
        clearClosure(0);
        index = current;
        check = current;
        lastBlocked = 0;
        count = 0;
        remembered = -1;
        isFirst = 1;
        end = distance - offset;
        if (end < 0)
            end = 0;
        isFound = 0;
        do {
            if (readAhead(routeList(), currentElement, index + 1) < 0) {
                rgTrace(&traceDebug, s_overrun1);
                goto done;
            }
            if (isEnd(routeList(), index + 1)) {
                rgTrace(&traceDebug, s_isTarget1);
                goto done;
            }
            if (offsetOf(routeList(), index) < end) {
                rgTrace(&traceDebug, s_noAlternative);
                goto done;
            }
            readWay(routeList(), index, &twid, &direction);
            if (readCrossing(twid, direction, &crossing)) {
                rgTrace(&traceWarning, s_treeError, twid, direction);
                goto done;
            }
            for (i = 0; i < crossing.m_count; i++) {
                if (crossing.m_parts[i].m_twid != crossing.m_part.m_twid && IS_ROAD(&crossing.m_parts[i])
                    && ROAD_DIRECTION(&crossing.m_parts[i]) - (&crossing.m_parts[i])->m_direction != 1
                    && !((crossing.m_parts[i].m_restrictions >> 13) & 1)) {
                    if (crossing.m_parts[i].m_twid == streetId(routeList(), index + 1))
                        continue;
                    isFound = 1;
                    break;
                }
            }
            index++;
            check = index;
        } while (!isFound);
    next:
        length = offsetOf(routeList(), index);
        while (isTurn(routeList(), index) || isJunction(routeList(), index)) {
            if (readAhead(routeList(), currentElement, index + 1) < 0) {
                rgTrace(&traceDebug, s_overrun2);
                goto done;
            }
            index++;
            check = index;
            if (isEnd(routeList(), index + 1)) {
                rgTrace(&traceDebug, s_isTarget2);
                goto done;
            }
            length = offsetOf(routeList(), index);
            if (length < end) {
                rgTrace(&traceDebug, s_crossing);
                goto finish;
            }
        }
        if (isFirst) {
            isFirst = 0;
            remembered = index;
            rgTrace(&traceDebug, s_remember, index);
        } else {
            remembered = -1;
            BLOCK_ELEMENT(index, s_block);
        }
        if (count >= 60) {
            rgTrace(&traceDebug, s_full);
            goto finish;
        }
        if (length < end) {
            rgTrace(&traceDebug, s_isAtEnd, length, end);
        finish:
            if (remembered >= 0) {
                BLOCK_ELEMENT(remembered, s_blockRemembered);
            }
            rgTrace(&traceDebug, s_worked, length, end);
            goto done;
        }
        limit = roadKindLimits[count];
        do {
            index++;
            if (readAhead(routeList(), currentElement, index) < 0) {
                rgTrace(&traceDebug, s_overrun3);
                goto done;
            }
            if (isEnd(routeList(), index + 1)) {
                rgTrace(&traceDebug, s_isTarget3);
                goto done;
            }
            check = index;
            length = offsetOf(routeList(), index);
            if (length < end)
                break;
            readWay(routeList(), index, &twid, &direction);
            if (!direction)
                direction = 1;
            else
                direction = 0;
            if (readCrossing(twid, direction, &crossing)) {
                rgTrace(&traceWarning, s_reverseTreeError, twid, direction);
                goto done;
            }
            isFound = 0;
            isBack = 0;
            for (i = 0; i < crossing.m_count; i++) {
                if ((int)ROAD_KIND(&crossing.m_parts[i]) <= limit && crossing.m_parts[i].m_twid != crossing.m_part.m_twid) {
                    if ((crossing.m_parts[i].m_restrictions >> 13) & 1) {
                        rgTrace(&traceDebug, s_restArea, twid, direction);
                    } else {
                        int isConnected = IS_CONNECTED(&crossing.m_parts[i]);
                        if (isConnected
                            && (&crossing.m_parts[i])->m_direction + ROAD_DIRECTION(&crossing.m_parts[i]) != 2
                            && crossing.m_parts[i].m_twid != streetId(routeList(), index - 1))
                            isBack = 1;
                        if (ROAD_DIRECTION(&crossing.m_parts[i]) - (&crossing.m_parts[i])->m_direction != 1
                            && crossing.m_parts[i].m_twid != streetId(routeList(), index + 1))
                            isFound = 1;
                    }
                }
            }
            if (isFound && remembered >= 0) {
                BLOCK_ELEMENT(remembered, s_blockRemembered);
                remembered = -1;
            }
            if (isBack)
                remembered = -1;
        } while (!isBack);
        goto next;
    done:;
        int real = distance - offsetOf(routeList(), current);
        if (real < 0)
            real = 0;
        length = lengthOf(routeList(), current);
        if (length > real)
            real = length;
        length = distance - offsetOf(routeList(), check);
        if (length > real)
            real = length;
        rgTrace(&traceInfo, s_lastBlocked, count ? lastBlocked : -1, count ? distance - offsetOf(routeList(), lastBlocked) : -1, check, length, real);
        if (blockedDistance)
            *blockedDistance = real;
        setJamEnd(drivenDistance(), jamBasket.m_offset * 3 / 2);
        restartDynaps();
        break;
    }
    case 200:
        if (jamBasket.m_offset >= 0)
            setJamEnd(drivenDistance(), jamBasket.m_offset * 3 / 2);
        restartDynaps();
        break;
    case 205:
        setJamEnd(0, 0);
        break;
    default:
        clearClosure(0);
        setJamEnd(0, 0);
        setDynapsTimer(0);
        break;
    }
    stopScout(1);
    resetScout(s_caller);
    setOptimizerState(s_caller, 0);
    isJamChanged = 1;
    lastJam = -1;
    startScout();
}
