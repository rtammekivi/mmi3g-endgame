/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

enum { TRACK_RESULT = 4030, MAX_TRACK_POINTS = 200 };
enum { FORMAT_MERCATOR = 3, FORMAT_MOST = 5 };

typedef struct SMostTrackPoint {
    int m_x;
    int m_y;
    int m_level;
    int m_id;
    int m_16;
    int m_direction;
    int m_kind;
} SMostTrackPoint;

typedef struct SCountryPosition {
    unsigned m_id;
    int m_x;
    int m_y;
    int m_12;
    unsigned short m_level;
    unsigned short m_direction;
    unsigned short m_kind;
} SCountryPosition;

typedef int (*FMostTrackData)(int first, int second, int isMore, int amount, const SMostTrackPoint *points);

typedef struct SMostTrackOrder {
    int m_id;
    int m_type;
    int m_first;
    int m_second;
    unsigned m_firstId;
    unsigned m_lastId;
    int m_amount;
    FMostTrackData m_send;
} SMostTrackOrder;

extern const char s_noTarget[] __asm__("s_09a2373c");
extern const char s_noPoints[] __asm__("s_09a2375c");
extern const char s_noTrackPoint[] __asm__("s_09a2377c");

int currentDestination(void) __asm__("FUN_08ed5fd8");
int getPositionAmount(int destination) __asm__("FUN_08ed05d0");
int getCountryPosition(int country, int level, SCountryPosition *position) __asm__("FUN_08ed0208");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");

int mostSendTrackData(SMostOwner *owner) __asm__("FUN_093a0708");

static inline void sendError(SMostOwner *owner, int type, int id, const char *text)
{
    mostSendText(owner, type, id, -1, text);
}

int mostSendTrackData(SMostOwner *owner)
{
    SMostTrackPoint points[MAX_TRACK_POINTS];
    SCountryPosition position;
    STmcPosition source;
    SMostContext *context = owner->m_context;
    const SMostTrackOrder *order = (const SMostTrackOrder *)context->m_order;
    unsigned firstId = order->m_firstId;
    unsigned lastId = order->m_lastId;
    int maximum = order->m_amount;
    FMostTrackData send;
    int first = order->m_first;
    int second = order->m_second;
    unsigned id;
    int amount = 0;
    int isMore = 0;
    SMostTrackPoint *point = points;
    SMostOrder *result = mostOpenResult(owner);
    result->m_type = TRACK_RESULT;
    result->m_id = context->m_order->m_id;
    send = ((const SMostTrackOrder *)context->m_order)->m_send;
    int destination = currentDestination();
    if (destination < 0) {
        sendError(owner, context->m_order->m_type, context->m_order->m_id, s_noTarget);
        navTrace(&mostInfo, s_noTarget);
        return -1;
    }
    int positions = getPositionAmount(destination);
    if (positions <= 0) {
        sendError(owner, context->m_order->m_type, context->m_order->m_id, s_noPoints);
        navTrace(&mostInfo, s_noPoints);
        return -1;
    }
    for (int i = 0; i < positions; i++) {
        int level = i;
        if (i != 0) {
            if (i == positions - 1)
                level = 1;
            else
                level = i + 1;
        }
        if (getCountryPosition(destination, level, &position) < 0) {
            sendError(owner, context->m_order->m_type, context->m_order->m_id, s_noTrackPoint);
            navTrace(&mostInfo, s_noTrackPoint);
            return -1;
        }
        id = position.m_id;
        if (firstId > id || id > lastId)
            continue;
        point->m_kind = position.m_kind;
        point->m_level = position.m_level;
        point->m_id = position.m_id;
        source.m_x = position.m_x;
        source.m_y = position.m_y;
        convertCoordinates(FORMAT_MERCATOR, source.m_x, source.m_y, FORMAT_MOST, &point->m_x, &point->m_y);
        point->m_direction = position.m_direction;
        point++;
        if (++amount >= maximum) {
            for (int j = i; j < positions; j++) {
                getCountryPosition(destination, j, &position);
                id = position.m_id;
                if (id > firstId && lastId > id) {
                    isMore = 1;
                    break;
                }
            }
            break;
        }
    }
    send(first, second, isMore, amount, points);
    mostSendResult(owner);
    return 0;
}
