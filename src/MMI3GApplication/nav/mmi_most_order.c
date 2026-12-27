/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strncpy=0x0804b1ac memcpy=0x08049910 */
#include "mmiMostOrder.h"

typedef struct SMostStateResult {
    int m_id;
    int m_type;
    int m_state;
    int m_value;
    SMostVersion m_navigation;
} SMostStateResult;

enum { STATE_WAITING = 2, STATE_FAILED, STATE_INSTALLING, STATE_NO_DISC = 130, STATE_RESULT = 5 };

void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);

extern const char s_file[] __asm__("s_09919740");
extern const char s_notClosed[] __asm__("s_099197c4");
extern const char s_full[] __asm__("s_099197f0");
extern const char s_tripInfo[] __asm__("s_099197fc");
extern const char s_requestNotClosed[] __asm__("s_09919830");
extern const char s_started[] __asm__("s_0991985c");
extern const char s_noMedium[] __asm__("s_09919870");
extern const char s_wrongState[] __asm__("s_09919890");
extern const char s_operable[] __asm__("s_099198b4");
extern const char s_fatal[] __asm__("s_099198dc");
extern const char s_state[] __asm__("s_09919900");
extern const char s_disk[] __asm__("s_0991992c");

extern SMostOrder *openResult __asm__("d_09a5c038");
extern int openRequest __asm__("d_09a5c034");

extern void *const startTiming __asm__("d_09874e6c");

int openEntry(void *queue, SMostOrder **entry, int size, int flags) __asm__("FUN_09389464");
int closeEntry(void *queue) __asm__("FUN_093895cc");
int discardEntry(void *queue) __asm__("FUN_093894c0");
void dumpResult(const SMostOrder *result, CTmcTraceLevel *level) __asm__("FUN_08ef8f84");
void dumpRequest(const SMostOrder *request, CTmcTraceLevel *level) __asm__("FUN_08ef9858");
int getLimitState(void) __asm__("FUN_08ef9f84");
int requestDisc(int device, int disc) __asm__("FUN_082d3060");
void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");
int sendUserResult(const SMostOrder *result) __asm__("FUN_08ef9f68");

const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
void mostSendTripInfo(SMostOwner *owner, int first, int second, int third, int fourth) __asm__("FUN_08ef5dd8");
void mostSendStart(SMostOwner *owner) __asm__("FUN_08ef5f90");
void mostSendDiskState(SMostOwner *owner, int disk, int value) __asm__("FUN_08ef61d8");
void mostSendAnswer(SMostOwner *owner, int first, int second) __asm__("FUN_08ef6298");
int mostReadGuidance(const SMostTarget *target, SMostGuidance *guidance) __asm__("FUN_08ef5b7c");

int mostReadGuidance(const SMostTarget *target, SMostGuidance *guidance)
{
    if (!target || !guidance) {
        navTrace(&mostError, s_file, 359, -1);
        return -2;
    }
    guidance->m_136 = target->m_guidance.m_136;
    guidance->m_type = target->m_guidance.m_type;
    guidance->m_amount = target->m_guidance.m_amount;
    guidance->m_serial = *&target->m_guidance.m_serial;
    for (int i = 0; i < guidance->m_amount; i++)
        guidance->m_values[i] = target->m_guidance.m_values[i];
    return 0;
}

int mostSendResult(SMostOwner *owner)
{
    if (!owner || !openResult) {
        navTrace(&mostError, s_file, 639, -1);
        return -1;
    }
    dumpResult(openResult, &mostDebug);
    int result;
    unsigned kind = openResult->m_id & 0xff000000;
    if (kind >= 0x02000000 && kind <= 0x04000000)
        result = sendUserResult(openResult);
    else
        result = closeEntry(owner->m_context->m_results);
    openResult = 0;
    return result;
}

SMostOrder *mostOpenResult(SMostOwner *owner)
{
    SMostOrder *result;
    if (!owner) {
        navTrace(&mostError, s_file, 666, -1);
        return 0;
    }
    if (openResult) {
        navTrace(&mostNotice, s_notClosed);
        mostCancelResult();
    }
    if (openEntry(owner->m_context->m_results, &result, sizeof(SMostOrder), 0))
        result = 0;
    else
        openResult = result;
    return result;
}

const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text)
{
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 941, 0);
        return s_full;
    }
    result->m_id = id;
    result->m_type = -1;
    result->m_values[1] = value;
    result->m_values[0] = kind;
    if (text) {
        strncpy(&result->m_data[8], text, 255);
        result->m_data[263] = 0;
    } else {
        result->m_data[8] = 0;
    }
    mostSendResult(owner);
    return &result->m_data[8];
}

void mostSendTripInfo(SMostOwner *owner, int first, int second, int third, int fourth)
{
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 698, 0);
        return;
    }
    navTrace(&mostInfo, s_tripInfo, first, second, third, fourth);
    result->m_id = 0;
    result->m_type = 68;
    result->m_values[0] = first;
    result->m_values[1] = second;
    result->m_values[2] = third;
    result->m_values[3] = fourth;
    mostSendResult(owner);
}

int mostSendRequest(SMostOwner *owner, SMostOrder *request)
{
    if (!owner || !openRequest) {
        navTrace(&mostError, s_file, 719, 0);
        return -1;
    }
    openRequest = 0;
    dumpRequest(request, &mostInfo);
    return closeEntry(owner->m_context->m_requests);
}

SMostOrder *mostOpenRequest(SMostOwner *owner)
{
    SMostOrder *request;
    if (!owner) {
        navTrace(&mostError, s_file, 734, -1);
        return 0;
    }
    if (openRequest) {
        navTrace(&mostNotice, s_requestNotClosed);
        mostCancelRequest();
    }
    if (openEntry(owner->m_context->m_requests, &request, 40, 0))
        request = 0;
    else
        openRequest = 1;
    return request;
}

void mostSendStart(SMostOwner *owner)
{
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 761, 0);
        return;
    }
    result->m_id = 0;
    result->m_type = 1;
    result->m_values[0] = 128;
    result->m_values[1] = 0x107cbb;
    mostSendResult(owner);
    navTrace(&mostInfo, s_started);
}

void mostSetState(SMostOwner *owner, int id, int state, int value)
{
    if (!owner) {
        navTrace(&mostError, s_file, 778, -1);
        return;
    }
    if (state) {
        owner->m_context->m_nextState = state;
        owner->m_context->m_nextValue = value;
    } else {
        state = owner->m_context->m_nextState;
        value = owner->m_context->m_nextValue;
    }
    if (state == STATE_WAITING) {
        int limit = getLimitState();
        if (limit != STATE_WAITING) {
            if (limit == STATE_NO_DISC) {
                navTrace(&mostInfo, s_noMedium);
                state = limit;
                value = 0;
            } else {
                navTrace(&mostInfo, s_wrongState);
            }
        }
    }
    if (owner->m_context->m_state != state || state == STATE_INSTALLING) {
        if (state == STATE_NO_DISC)
            requestDisc(0, value & 15);
        if (state == STATE_WAITING)
            traceTiming(startTiming, s_operable);
        else if (state == STATE_FAILED)
            traceTiming(startTiming, s_fatal);
        navTrace(&mostDebug, s_state, state, state, value, value);
        SMostStateResult *result = (SMostStateResult *)mostOpenResult(owner);
        if (!result) {
            navTrace(&mostError, s_file, 837, 0);
            return;
        }
        result->m_id = id;
        result->m_type = STATE_RESULT;
        result->m_state = state;
        result->m_value = value;
        if (state == STATE_INSTALLING && value > 0) {
            memcpy(&result->m_navigation, &owner->m_context->m_versions.m_navigation, sizeof(result->m_navigation));
        } else {
            result->m_navigation.m_major[0] = 0;
            result->m_navigation.m_type = result->m_navigation.m_full[0] = 0;
            result->m_navigation.m_flags = 0;
        }
        mostSendResult(owner);
        owner->m_context->m_state = state;
    }
}

void mostSendDiskState(SMostOwner *owner, int disk, int value)
{
    if (!owner) {
        navTrace(&mostError, s_file, 883, -2);
        return;
    }
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 887, -1);
        return;
    }
    navTrace(&mostDebug, s_disk, disk, disk, value, value);
    result->m_id = 0;
    result->m_values[1] = disk;
    result->m_type = 7;
    result->m_values[0] = value;
    mostSendResult(owner);
    owner->m_context->m_diskState = disk;
    owner->m_context->m_diskValue = value;
}

void mostSendAnswer(SMostOwner *owner, int first, int second)
{
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 918, 0);
        return;
    }
    result->m_type = 67;
    *(int *)&result->m_data[16] = first;
    result->m_id = 0;
    result->m_values[2] = 1;
    result->m_values[3] = second;
    result->m_values[0] = 0;
    result->m_values[1] = 0;
    mostSendResult(owner);
}
