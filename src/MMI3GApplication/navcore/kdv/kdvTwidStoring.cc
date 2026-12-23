/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "kdvSort.h"
#include "kdvWay.h"

extern const char s_twidCount[] __asm__("s_098a07d4");
extern const char s_firstTwid[] __asm__("s_098a07ec");
extern const char s_noTarget[] __asm__("s_098a0764");
extern const char s_addFailed[] __asm__("s_098a0818");

int storeTwids(int number, int count, const unsigned *twids, int isComplete) __asm__("FUN_08ed3b5c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int storeTwids(int number, int count, const unsigned *twids, int isComplete)
{
    SKdvTarget *target = targetOf(number);
    if (!target) {
        kdvTrace(&traceKdvError, s_noTarget, -1, 1715, number);
        return -1;
    }
    int error = -1;
    if (count <= 0) {
        kdvTrace(&traceKdv, s_twidCount, count);
        if (!isComplete)
            return 0;
    } else {
        error = 0;
        kdvTrace(&traceKdv, s_firstTwid, count, *twids);
        int i;
        for (i = 0; (target->m_count < target->m_capacity) & (count > i); i++) {
            error = addTwid(target, *twids++);
            if (error) {
                kdvTrace(&traceKdvError, s_addFailed, error, 1740);
                break;
            }
        }
        if (!error) {
            if (areBoth(isComplete != 0, count > i))
                error = -1;
            else if (!i)
                return 0;
        }
    }
    touchTarget(target);
    kdvChanged();
    return error;
}
