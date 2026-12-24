/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 */
#include "mmiMostOrder.h"

typedef struct SMostJobLock SMostJobLock;

typedef struct SMostTrigger {
    int m_value;
    int m_command;
    char m_text[256];
} SMostTrigger;

enum { TRIGGER_RESULT = 19, TRIGGER_LOCK = 1, TRIGGER_UNLOCK };

extern const char s_line[] __asm__("s_09a210e8");
extern const char s_trigger[] __asm__("s_09a21160");

void *memcpy(void *target, const void *source, unsigned size);
int stopJobs(SMostJobLock *lock) __asm__("FUN_093983ac");
int startJobs(SMostJobLock *lock) __asm__("FUN_09398364");
SMostJobLock *getJobLock(void) __asm__("FUN_09398410");

int mostHandleTrigger(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_093984e0");

int mostHandleTrigger(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    SMostTrigger trigger;
    if (!owner || !event || !answer) {
        navTrace(&mostError, s_line, 169, -4);
        return -4;
    }
    int isHandled = 0;
    memcpy(&trigger, owner->m_context->m_order->m_data, sizeof(trigger));
    navTrace(&mostInfo, s_trigger, trigger.m_command, trigger.m_value, trigger.m_text);
    switch (trigger.m_command) {
    case TRIGGER_LOCK:
        if (stopJobs(getJobLock()))
            isHandled = 1;
        break;
    case TRIGGER_UNLOCK:
        if (startJobs(getJobLock()))
            isHandled = 1;
        break;
    }
    if (!isHandled)
        navTrace(&mostNotice, s_line, 193, 0);
    SMostOrder *result = mostOpenResult(owner);
    result->m_id = owner->m_context->m_order->m_id;
    result->m_type = TRIGGER_RESULT;
    result->m_values[0] = isHandled;
    mostSendResult(owner);
    return 0;
}
