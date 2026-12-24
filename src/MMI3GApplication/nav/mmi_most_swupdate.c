/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: strcmp=0x0804bcd4 strcpy=0x08048cd0 strchr=0x0804ce00 */
#include "mmiMostJob.h"

enum EUpdateOrder { ORDER_ACLINE = 2, ORDER_OPERATION = 4, ORDER_UPDATE = 14 };
enum { TRIPS = 8, SPACE_FLAGS = 324, UPDATE_ERROR = 14, EVENT_SIZE = 20 };

extern const short *characterTypes __asm__("d_09a610f0");
extern const char s_noCause[] __asm__("s_09a21180");
extern const char s_jobEvent[] __asm__("s_09a21184");
extern const char s_noVersion[] __asm__("s_09a21190");
extern const char s_newInterface[] __asm__("s_09a21194");
extern const char s_operation[] __asm__("s_09a211a4");
extern const char s_acline[] __asm__("s_09a211c0");
extern const char s_line[] __asm__("s_09a211c8");
extern const char s_updateJob[] __asm__("s_09a21240");
extern const char s_noJob[] __asm__("s_09a21254");
extern const char s_nested[] __asm__("s_09a21264");
extern const char s_startedUpdate[] __asm__("s_09a2127c");
extern const char s_failed[] __asm__("s_09a21298");
extern const char s_finished[] __asm__("s_09a212b4");
extern const char s_mainPage[] __asm__("s_09a212a8");
extern const char s_update[] __asm__("s_09a212ec");
extern const char s_errorText[] __asm__("s_09a212fc");
extern const char s_notLoaded[] __asm__("s_09a21304");

int strcmp(const char *first, const char *second);
char *strcpy(char *target, const char *source);
char *strchr(const char *text, int character);
int *getEventData(void *data, int size) __asm__("FUN_0938cdb0");
const char *mostSendText(SMostOwner *owner, int value, int id, int kind, const char *text) __asm__("FUN_08ef5d3c");
int registerXacInterface(void) __asm__("FUN_0827ce48");
void readCountries(void) __asm__("FUN_09390b74");
int selectDefaultCountry(void) __asm__("FUN_09390be8");
int isUpdateIdle(void) __asm__("FUN_093a0db4");
int waitForSpeech(int time, int mode) __asm__("FUN_09392368");
int updateSystem(const char *version) __asm__("FUN_08ebcfd0");
void logEvent(const char *text) __asm__("FUN_08ec9310");

int mostStartUpdate(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09398620");
int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09398844");
int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event) __asm__("FUN_09398914");
int copyWord(char *target, int size, const char *source) __asm__("FUN_093989f4");
int findWord(const char *list, const char *word, int value) __asm__("FUN_09398a88");

int mostStartUpdate(SMostOwner *owner, SMostEvent *event)
{
    SMostJob job;
    SMostContext *context = owner->m_context;
    const char *cause = s_noCause;
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    data[0] = 0;
    data[4] = 0;
    data[1] = context->m_order->m_type;
    data[3] = context->m_order->m_id;
    initJob(&job, owner, event, s_jobEvent, 6, 2);
    strcpy(job.m_92, s_noVersion);
    switch (context->m_order->m_type) {
    case ORDER_UPDATE: {
        data[2] = 15;
        cause = s_newInterface;
        const char *version = strchr(context->m_order->m_data + 20, '[');
        if (version) {
            unsigned i;
            for (i = 0; i < 31 && version[i] && version[i] != ']'; i++)
                job.m_92[i] = version[i];
            job.m_92[i] = 0;
        }
        break;
    }
    case ORDER_OPERATION:
        cause = s_operation;
        data[2] = 5;
        break;
    case ORDER_ACLINE:
        cause = s_acline;
        data[2] = 3;
        break;
    default:
        navTrace(&mostError, s_line, 174, 0);
        data[2] = data[1] + 1;
        break;
    }
    if (isUpdateIdle()) {
        navTrace(&mostInfo, s_updateJob, job.m_92, cause);
        int state = startJob(jobQueue, &job);
        if (state != 1) {
            navTrace(&mostError, s_line, 182, s_noJob);
            return -1;
        }
        data[4] = state;
    } else {
    navTrace(&mostNotice, s_nested);
    waitForSpeech(500, 2);
    int result = updateSystem(job.m_92);
    if (result > 0) {
        navTrace(&mostInfo, s_startedUpdate);
        return 0;
    }
    if (result < 0) {
        navTrace(&mostWarning, s_failed);
        logEvent(s_failed);
        openPage(owner, 0, s_mainPage);
        return 0;
    }
    navTrace(&mostInfo, s_finished);
    openPage(owner, 0, s_mainPage);
    }
    return 0;
}

int mostHandleUpdatePage(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    int result = mostCheckAnswer(owner, answer);
    switch (result) {
    default:
        return -4;
    case 0:
        *data = 1;
        openPage(owner, 0, s_mainPage);
        return 0;
    case 1:
    case 2:
    case 3:
        return 1;
    }
}

int mostRestartAfterUpdate(SMostOwner *owner, SMostEvent *event)
{
    event->m_size = EVENT_SIZE;
    int *data = getEventData(event->m_24, EVENT_SIZE);
    if (!data[0]) {
        navTrace(&mostWarning, s_update, s_errorText);
        mostSendText(owner, UPDATE_ERROR, data[3], -1, s_notLoaded);
    }
    for (int i = 0; i < TRIPS; i++) {
        mostResetTrip(&mostGlobals.m_memory->m_trips[i], 1);
        mostGlobals.m_memory->m_tripStates[i] = 0;
    }
    mostGlobals.m_memory->m_434628 = 0;
    mostGlobals.m_memory->m_state = 0;
    mostGlobals.m_memory->m_434636 = 0;
    registerXacInterface();
    readCountries();
    selectDefaultCountry();
    return 0;
}

int copyWord(char *target, int size, const char *source)
{
    int i;
    if (*source == '"') {
        source++;
        for (i = 0; i < size && source[i] && source[i] != '"'; i++)
            target[i] = source[i];
    } else {
        for (i = 0; i < size && source[i] && source[i] != ',' && !(characterTypes[source[i]] & SPACE_FLAGS); i++)
            target[i] = source[i];
    }
    if (i == size)
        target[--i] = 0;
    else
        target[i] = 0;
    return i;
}

int findWord(const char *list, const char *word, int value)
{
    char text[50];
    int length;
    int isValid = list && word;
    if (isValid) {
    while ((length = copyWord(text, sizeof(text), list)) > 0) {
        list += length;
        if (!strcmp(text, word))
            return value;
        while (*list) {
            if (*list == ',') {
                list++;
                while (characterTypes[*list] & SPACE_FLAGS)
                    list++;
                break;
            }
            if (characterTypes[*list] & SPACE_FLAGS)
                return 0;
            list++;
        }
    }
    }
    return 0;
}
