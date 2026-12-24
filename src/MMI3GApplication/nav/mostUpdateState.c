/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strncmp=0x0804b0cc */
#include "mmiMostOrder.h"

enum EMostDiskState { DISK_IDLE, DISK_OPERABLE = 2, DISK_ERROR = 129, DISK_REQUEST };
enum ECdState { CD_START = 0, CD_REMOVED = 6, CD_INSERTED, CD_REFUSED, CD_CHANGED = 13 };

typedef struct SMostDisk {
    int m_0[6];
    int m_request;
    int m_28;
    int m_isLoaded;
} SMostDisk;

typedef struct SMostRing SMostRing;

typedef struct SMostUpdateEvent {
    int m_0[5];
    char m_name[20];
    int m_id;
} SMostUpdateEvent;

extern SMostDisk mostDisk __asm__("d_09d95754");
extern int jobQueue[] __asm__("d_09d94d18");
extern int insertState __asm__("d_09a6050c");
extern int isDiskInfoPending __asm__("d_09a60508");
extern const char s_error[] __asm__("s_09a1f560");
extern const char s_ok[] __asm__("s_09a1f570");
extern const char s_request[] __asm__("s_09a1f57c");
extern const char s_operable[] __asm__("s_09a1f590");
extern const char s_script[] __asm__("s_09a1f5a0");
extern const char s_notSupported[] __asm__("s_09a1f5a8");
extern const char s_mainPage[] __asm__("s_09a1f5b8");
extern const char s_errorHandler[] __asm__("s_09a1f5d4");
extern const char s_errorPageBack[] __asm__("s_09a1f5e8");
extern const char s_errorMainPage[] __asm__("s_09a1f60c");

int strncmp(const char *first, const char *second, unsigned size);
int getCdState(void) __asm__("FUN_08e8be80");
int updateCdStatus(void) __asm__("FUN_08e8bf60");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int mostSendLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7740");
int mostSendDataLanguages(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7880");
int mostSendSpeakers(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_08ef7970");
int *peekRing(SMostRing *ring, int a, int b) __asm__("FUN_09389334");
int removeRingItem(SMostRing *ring) __asm__("FUN_08ea1958");
int goBack(SMostOwner *owner, int a, int b) __asm__("FUN_0938df10");
int cancelJobs(int *queue) __asm__("FUN_0939093c");
void prepareJob(int options, void (*onWaiting)(void)) __asm__("FUN_09392440");
int mostSendDatabaseState(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09394a64");
int mostSendDiskInfo(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09394b08");
int mostSendDatabaseInfo(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_093991b4");
int mostHandleScript(SMostOwner *owner, SMostEvent *event, const SMostUpdateEvent *order) __asm__("FUN_0939a2fc");
void mostHandleWaiting(void) __asm__("FUN_0939a814");

int mostCheckDisk(SMostOwner *owner, SMostEvent *event, int isAnswer) __asm__("FUN_09392850");
int mostUpdateDiskState(SMostOwner *owner, SMostEvent *event) __asm__("FUN_0939293c");
int mostHandleUpdateOrder(SMostOwner *owner, SMostEvent *event, const SMostUpdateEvent *order) __asm__("FUN_09392a28");
void mostRemoveRequest(SMostOwner *owner, const SMostUpdateEvent *event) __asm__("FUN_09392b20");
int mostHandleError(SMostOwner *owner, SMostEvent *event, int error) __asm__("FUN_09392b80");

int mostCheckDisk(SMostOwner *owner, SMostEvent *event, int isAnswer)
{
    int state = getCdState();
    if (state != insertState) {
        if (state == CD_REMOVED || insertState == CD_REMOVED || state == CD_INSERTED || insertState == CD_INSERTED
            || state == CD_REFUSED || insertState == CD_REFUSED || state == CD_CHANGED || insertState == CD_START) {
            isDiskInfoPending = mostSendDiskInfo(owner, event, 0);
            mostSendDatabaseInfo(owner, event, 0);
            mostSendDataLanguages(owner, event, 0);
            mostSendLanguages(owner, event, 0);
            mostSendSpeakers(owner, event, 0);
        }
        insertState = state;
    } else if (isDiskInfoPending) {
        isDiskInfoPending = mostSendDiskInfo(owner, event, 0);
    }
    mostSendDatabaseState(owner, event, 0);
    return 0;
}

int mostUpdateDiskState(SMostOwner *owner, SMostEvent *event)
{
    int error = updateCdStatus();
    if (error) {
        if (owner->m_context->m_state != DISK_ERROR) {
            navTrace(&mostWarning, s_error, error);
            mostSetState(owner, 0, DISK_ERROR, error);
        }
    } else if (owner->m_context->m_state == DISK_ERROR) {
        if (!mostDisk.m_isLoaded && mostDisk.m_request >= 0) {
            navTrace(&mostNotice, s_ok, s_request);
            mostSetState(owner, 0, DISK_REQUEST, mostDisk.m_request);
        } else {
            navTrace(&mostNotice, s_ok, s_operable);
            mostSetState(owner, 0, DISK_OPERABLE, 0);
        }
    } else {
        mostSetState(owner, 0, DISK_IDLE, 0);
    }
    return mostCheckDisk(owner, event, 0);
}

static inline void sendError(SMostOwner *owner, int error, const char *text)
{
    SMostOrder *request = owner->m_context->m_order;
    int type = request->m_type;
    int id = request->m_id;
    mostSendText(owner, type, id, error, text);
}

int mostHandleUpdateOrder(SMostOwner *owner, SMostEvent *event, const SMostUpdateEvent *order)
{
    if (!strncmp(s_script, order->m_name, 4))
        return mostHandleScript(owner, event, order);
    sendError(owner, -2, s_notSupported);
    return 1;
}

void mostRemoveRequest(SMostOwner *owner, const SMostUpdateEvent *event)
{
    int *request = peekRing(owner->m_context->m_updates, 0, 0);
    if (request && *request == event->m_id)
        removeRingItem(owner->m_context->m_updates);
}

int mostHandleError(SMostOwner *owner, SMostEvent *event, int error)
{
    if (error < 0) {
        switch (error) {
        case -1:
            navTrace(&mostWarning, s_errorHandler);
            return 0;
        case -2:
            navTrace(&mostWarning, s_errorPageBack);
            goBack(owner, 0, 0);
            return 0;
        default:
            navTrace(&mostWarning, s_errorMainPage, error);
            prepareJob(4, mostHandleWaiting);
            cancelJobs(jobQueue);
            openPage(owner, 0, s_mainPage);
        }
    }
    return 0;
}
