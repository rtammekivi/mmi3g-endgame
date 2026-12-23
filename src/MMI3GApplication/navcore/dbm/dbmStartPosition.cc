/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "dbmData.h"
#include "dbmTrace.h"

enum { POSITION_BASKET = 4, MATCH_BASKET = 3, SIMULATED = 8, RETRY_TIME = 200, WAIT_TIME = 33 };
enum { STATE_NONE, STATE_OFF, STATE_FAILED, STATE_POSITION, STATE_MATCHED };
enum { HAS_TWID = 1, HAS_POSITION = 2, AT_BORDER = 4 };
enum { STEP_HOME, STEP_FIRST_POSITION, STEP_NEXT_POSITION, STEP_FIRST_START, STEP_NEXT_START, STEP_END, NO_PLACE = -11 };

struct SPositionMessage {
    int m_state;
    SKdvPoint m_position;
    int m_twid;
    int m_border;
    char m_unknown24[68];
};

struct SMatchMessage {
    char m_unknown0[44];
    SKdvPoint m_position;
    char m_unknown56[428];
};

struct SStartPlace {
    int m_unknown0;
    const char *m_name;
    SKdvPoint m_position;
};

extern int s_startIndex __asm__("d_09a5bdd8");
extern const char s_begin[] __asm__("s_09886364");
extern const char s_notInitialised[] __asm__("s_09886390");
extern const char s_basketFailed[] __asm__("s_098863d0");
extern const char s_twid[] __asm__("s_098863f4");
extern const char s_border[] __asm__("s_09886404");
extern const char s_searchPlace[] __asm__("s_09886420");
extern const char s_unknownPlace[] __asm__("s_09886458");
extern const char s_defaultPlace[] __asm__("s_09886460");
extern const char s_startPlace[] __asm__("s_09886468");
extern const char s_end[] __asm__("s_09886490");
extern const char s_timeout[] __asm__("s_098864c4");

int hasTestMode(int mode) __asm__("FUN_08eabae8");
short readBasket(int basket, void *data, unsigned size) __asm__("FUN_08e82bdc");
int simulatePosition(SMatchMessage *match, SPositionMessage *position) __asm__("FUN_0829a528");
int waitTicks(int ticks) __asm__("FUN_08e880d8");
int readClock() __asm__("FUN_08e882c4");
int hasNoPoint(const SKdvPoint *point) __asm__("FUN_0827c2f0");
void clearPoint(SKdvPoint *point) __asm__("FUN_0827c2cc");
int firstPlace(int index, SStartPlace *place) __asm__("FUN_08edb370");
int firstPosition(SStartPlace *place) __asm__("FUN_08edb40c");
int nextPosition(SStartPlace *place) __asm__("FUN_08edb448");
int firstStart(SStartPlace *place) __asm__("FUN_08edb324");
int nextStart(SStartPlace *place) __asm__("FUN_08edb348");
int findStartPosition(int *twid, SKdvPoint *position, const char *reason, int timeout, int isTraced) __asm__("FUN_08eabb14");

int findStartPosition(int *twid, SKdvPoint *position, const char *reason, int timeout, int isTraced)
{
    SPositionMessage message;
    SMatchMessage match;
    STraceChannel *channel = &traceDbm;
    if (!isTraced)
        channel = 0;
    if (reason)
        dbmTrace(channel, s_begin, reason);
    short status;
    do {
        if (hasTestMode(SIMULATED)) {
            if (simulatePosition(&match, &message) || !(message.m_state == STATE_POSITION || message.m_state == STATE_MATCHED)) {
                if (reason)
                    dbmTrace(channel, s_notInitialised);
                status = readBasket(POSITION_BASKET, &message, sizeof(message));
            } else {
                status = sizeof(message);
            }
        } else {
            status = readBasket(POSITION_BASKET, &message, sizeof(message));
        }
        if ((unsigned short)status != sizeof(message)) {
            dbmTrace(channel, s_basketFailed);
            message.m_state = STATE_NONE;
            waitTicks(RETRY_TIME);
        }
        int result = 0;
        if (message.m_state == STATE_MATCHED && message.m_twid) {
            if (twid) {
                *twid = message.m_twid;
                if (reason)
                    dbmTrace(channel, s_twid, message.m_twid);
            }
            result = HAS_TWID;
            if (message.m_border == 1) {
                result = HAS_TWID | AT_BORDER;
                if (areBoth(reason != 0, twid != 0))
                    dbmTrace(channel, s_border, *twid);
            }
        }
        if (message.m_state == STATE_POSITION || message.m_state == STATE_MATCHED) {
            if (!hasNoPoint(&message.m_position)) {
                if (position)
                    *position = message.m_position;
                result |= HAS_POSITION;
            }
        }
        if (!result && hasTestMode(SIMULATED)) {
            if (reason)
                dbmTrace(channel, s_searchPlace);
            if (position) {
                SStartPlace place;
                const char *name = s_unknownPlace;
                unsigned step = STEP_HOME;
                clearPoint(position);
                status = firstPlace(s_startIndex, &place);
                do {
                    switch (step) {
                    case STEP_HOME:
                        step++;
                        break;
                    case STEP_FIRST_POSITION:
                        step++;
                        status = firstPosition(&place);
                        break;
                    case STEP_NEXT_POSITION:
                        status = nextPosition(&place);
                        if (status < 0)
                            step++;
                        break;
                    case STEP_FIRST_START:
                        step++;
                        status = firstStart(&place);
                        break;
                    case STEP_NEXT_START:
                        status = nextStart(&place);
                        if (status < 0)
                            step++;
                        break;
                    case STEP_END:
                        status = NO_PLACE;
                        break;
                    }
                    if (!status) {
                        if (hasNoPoint(position)) {
                            *position = place.m_position;
                            name = s_defaultPlace;
                        }
                        for (short fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
                            if (place.m_position.m_x >= s_dbmFes[fe].m_minX && place.m_position.m_x <= s_dbmFes[fe].m_maxX
                                && place.m_position.m_y >= s_dbmFes[fe].m_minY && place.m_position.m_y <= s_dbmFes[fe].m_maxY) {
                                step = STEP_END;
                                *position = place.m_position;
                                name = place.m_name;
                                break;
                            }
                        }
                    }
                } while ((int)step < STEP_END);
                dbmTrace(channel, s_startPlace, position->m_x, position->m_y, name);
            }
            result = HAS_POSITION;
        }
        if (areBoth(position != 0, !result) && !hasTestMode(SIMULATED)) {
            if ((unsigned short)readBasket(MATCH_BASKET, &match, sizeof(match)) == sizeof(match) && !hasNoPoint(&match.m_position)) {
                *position = match.m_position;
                result = HAS_POSITION;
            }
        }
        if (result || message.m_state == STATE_OFF || message.m_state == STATE_FAILED) {
            if (reason)
                dbmTrace(channel, s_end, reason, result);
            return result;
        }
        if (readClock() + WAIT_TIME > timeout)
            break;
        waitTicks(WAIT_TIME);
    } while (readClock() <= timeout);
    dbmTrace(channel, s_timeout, timeout);
    return 0;
}
