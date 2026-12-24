/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "gra_iz.h"

extern const char s_unknownOrder[] __asm__("s_09a23fa4");
extern const char s_started[] __asm__("s_09a23fc4");
extern const char s_noAllocator[] __asm__("s_09a2400c");
extern const char s_initialized[] __asm__("s_09a2402c");
extern const char s_available[] __asm__("s_09a2403c");
extern const char s_openFailed[] __asm__("s_09a24054");
extern const char s_restart[] __asm__("s_09a2406c");
extern const char s_waiting[] __asm__("s_09a24090");
extern const char s_shortOverflow[] __asm__("s_09a240d0");
extern const char s_intOverflow[] __asm__("s_09a240f4");
extern const char s_file[] __asm__("s_09a24118");
extern const char s_unknownManeuver[] __asm__("s_09a24168");
extern const char s_distanceSent[] __asm__("s_09a241a8");
extern const char s_distanceFailed[] __asm__("s_09a241dc");

int gra_handle_order()
{
    unsigned int size = 2000;
    short device;
    SGraOrder *order = readOrder(&graReply, &size, &device);
    int isHandled = 0;
    if (order) {
        switch (order->m_kind) {
        case DISTANCE_ORDER:
            gra_handle_distance_to_maneuver_id(order, &graPoint);
            isHandled = 1;
            break;
        case ZOOM_ORDER:
        case SPLIT_ZOOM_ORDER:
            gra_handle_intersection_description(order, graPicture, 10011);
            isHandled = 1;
            break;
        case CANCEL_ORDER:
            cancelPicture(&graReply);
            isHandled = 1;
            break;
        default:
            rgTrace(&graWarning, s_unknownOrder, order->m_kind);
            isHandled = 1;
            break;
        }
    }
    return isHandled;
}

void gra_iz_task()
{
    short delay = 50;
    int waited = 0;
    int rounds = 0;
    initGraMemory();
    rgTrace(&graWarning, s_started, graVersion(), graDate());
restart:
    while (!gra_DbmInit()) {
        rgTrace(&graWarning, s_noAllocator);
        graSleep(200);
    }
    rgTrace(&graWarning, s_initialized);
    if (gra_DbmIsAvailable()) {
        rgTrace(&graWarning, s_available);
        initDatabase();
        closeDatabase();
    }
    registerXacInterface();
    if (openDatabase())
        debugPrint(s_openFailed);
    memset(graState, 0, 40);
    initGraState();
    startIntersectionZoom();
    for (;;) {
        int isIdle = runIntersectionZoom() == 0;
        if (gra_handle_order())
            isIdle = 0;
        if (!gra_DbmIsAvailable()) {
            rgTrace(&graWarning, s_restart);
            gra_DbmExit();
            goto restart;
        }
        if (isIdle) {
            delay += 2;
            if (delay > 30)
                delay = 30;
            rounds++;
            if (rounds % 50 == 0)
                rgTrace(&graWarning, s_waiting, waited * 10);
            short ticks = delay / 10;
            waited += ticks;
            graSleep(ticks);
        } else {
            delay = 6;
            waited = 0;
            rounds = 0;
        }
    }
}

int allocateVectors()
{
    int isAllocated = ways != 0;
    if (!ways) {
        ways = (int *)allocateGra(2400);
        sideWays = ways + 200;
        lineWays = sideWays + 200;
        routeWays = (int *)allocateGra(800);
        lineAngles = (short *)allocateGra(1200);
        nextStarts = lineAngles + 200;
        nextEnds = nextStarts + 200;
        wayDirections = (char *)allocateGra(1400);
        wayFlags = wayDirections + 200;
        sideDirections = wayFlags + 200;
        sideFlags = sideDirections + 200;
        lineDirections = sideFlags + 200;
        lineLengths = lineDirections + 200;
        lineFlags = lineLengths + 200;
        routeLengths = (int *)allocateGra(800);
        if (ways && routeWays && lineAngles && wayDirections && routeLengths) {
            isAllocated = 1;
        } else {
            isAllocated = 0;
            if (ways)
                freeGra(ways);
            if (routeWays)
                freeGra(routeWays);
            if (lineAngles)
                freeGra(lineAngles);
            if (wayDirections)
                freeGra(wayDirections);
            if (routeLengths)
                freeGra(routeLengths);
        }
    }
    return isAllocated;
}

int squareRoot(unsigned int value)
{
    unsigned int root = 0;
    unsigned int bit = 0x40000000;
    do {
        unsigned int trial = root + bit;
        root >>= 1;
        if (trial <= value) {
            value -= trial;
            root += bit;
        }
        bit >>= 2;
    } while (bit);
    if (root < value)
        root++;
    return root;
}

int isPassable(const SGraWay *way, int origin)
{
    int isOpen = 0;
    if (!(way->m_class & NO_CLASS)) {
        int access = way->m_access & ACCESS_MASK;
        if ((access == 8 && way->m_isReverse == 0) || (access == 16 && way->m_isReverse == 1) || access == 24
            || way->m_access >= 0) {
            if (way->m_id != origin)
                isOpen = 1;
        }
    }
    return isOpen;
}

static inline int hasFlag(unsigned int flags, int bit)
{
    return (flags >> bit) & 1;
}

static inline int appendVector(int way, int direction, int length, unsigned int flags)
{
    if (vectorAmount >= MAXIMUM_VECTORS)
        return 0;
    lineWays[vectorAmount] = way;
    lineDirections[vectorAmount] = direction;
    lineLengths[vectorAmount] = length;
    lineFlags[vectorAmount] = flags;
    vectorAmount++;
    return 1;
}

int addVector(int way, int direction, int length, unsigned int flags)
{
    if (length == UNKNOWN_LENGTH)
        length = 0;
    for (short i = 0; i < vectorAmount; i++) {
        if (lineWays[i] == way) {
            if (hasFlag(flags, 3)) {
                if (hasFlag(lineFlags[i], 0) || hasFlag(lineFlags[i], 5))
                    return 1;
                if (length == 0 || (lineLengths[i] != 0 && lineLengths[i] < length)) {
                    lineDirections[i] = direction;
                    lineLengths[i] = length;
                    lineFlags[i] = flags;
                }
            }
            if (hasFlag(flags, 0)) {
                if (!appendVector(way, direction, length, flags))
                    return 0;
            }
            return 1;
        }
    }
    return appendVector(way, direction, length, flags);
}

void writeShort(unsigned int value)
{
    if (pictureNext + 2 <= pictureEnd) {
        *pictureNext++ = value >> 8;
        *pictureNext++ = value;
    } else {
        rgTrace(&graWarning, s_shortOverflow);
    }
}

void writeInt(unsigned int value)
{
    if (pictureNext + 4 <= pictureEnd) {
        *pictureNext++ = value >> 24;
        *pictureNext++ = value >> 16;
        *pictureNext++ = value >> 8;
        *pictureNext++ = value;
    } else {
        rgTrace(&graWarning, s_intOverflow);
    }
}

void gra_handle_distance_to_maneuver_id(const SGraOrder *order, const SGraPoint *point)
{
    SGraPosition position;
    SGraManeuvers maneuvers;
    int way;
    int distance;
    int error = 0;
    initDetails(maneuvers.m_details);
    if (order->m_kind != DISTANCE_ORDER)
        navAssertFailed(0, s_file, 1781);
    memset(&position, 0, sizeof(position));
    position.m_request = order->m_request;
    readBasket(7, &maneuvers, sizeof(maneuvers));
    int index = findManeuver(order->m_request, &maneuvers);
    if (index >= 0) {
        position.m_distance = 0;
        for (int i = 0; i <= index; i++)
            position.m_distance += maneuvers.m_maneuvers[i].m_distance;
        readPosition(point, &way, &distance);
        convertCoordinates(3, point->m_x, point->m_y, 5, &position.m_x, &position.m_y);
    } else {
        error = UNKNOWN_MANEUVER;
        rgTrace(&graWarning, s_unknownManeuver, order->m_request);
    }
    if (gra_send_position(&position, error) == 0)
        rgTrace(&graWarning, s_distanceSent, order->m_request, error);
    else
        rgTrace(&graWarning, s_distanceFailed, order->m_request);
}
