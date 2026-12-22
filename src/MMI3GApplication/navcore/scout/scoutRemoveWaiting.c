/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -fno-omit-frame-pointer */
#include "scoutLabel.h"

enum { SCOUT_ERROR_WAITING = 13 };

extern const char s_argumentError[] __asm__("s_09427874");

void failSearch(int *context, int error) __asm__("FUN_08049cac") __attribute__((noreturn));

void scoutRemoveWaiting(ScoutQueue *queue, ScoutLabel *label)
{
    ScoutLabel *previous;
    if (!queue) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 642, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    if (!label) {
        tmcTrace(&scoutTraceError, s_argumentError, SCOUT_ERROR_ARGUMENT, 643, errorText(SCOUT_ERROR_ARGUMENT));
        return;
    }
    previous = queue->m_waiting;
    label->m_flags &= ~SCOUT_LABEL_WAITING;
    if (previous == label) {
        queue->m_waiting = previous->m_next;
        return;
    }
    if (previous) {
        while (previous->m_next) {
            if (previous->m_next == label) {
                previous->m_next = previous->m_next->m_next;
                return;
            }
            previous = previous->m_next;
        }
    }
    failSearch(s_errorContext, SCOUT_ERROR_WAITING);
}
