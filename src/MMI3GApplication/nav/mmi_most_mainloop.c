/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

typedef struct SMostLoadAnswer {
    int m_0[9];
    unsigned m_state;
    int m_progress;
} SMostLoadAnswer;

enum { LOADED, LOADING, REQUESTING, CANCELED };
enum { FULLY_OPERABLE = 2, REQUESTING_DATA = 130, LOADING_DATA = 131 };

extern char nameCache[] __asm__("d_09d2e608");
extern int isGlobalLoaded __asm__("d_09a605e4");
extern const char s_operable[] __asm__("s_09a23b38");
extern const char s_loaded[] __asm__("s_09a23ba8");
extern const char s_loading[] __asm__("s_09a23bc8");
extern const char s_requesting[] __asm__("s_09a23bdc");
extern const char s_canceled[] __asm__("s_09a23bf4");
extern const char s_failed[] __asm__("s_09a23c1c");
extern const char s_noEvent[] __asm__("s_09a23c40");
extern const char s_file[] __asm__("s_09a23c68");

void clearNames(char *cache) __asm__("FUN_093901bc");
void setTaskState(int state) __asm__("FUN_08ea9ba8");
int clearTaskFlag(int flag) __asm__("FUN_093a0d88");
int setTaskFlag(int flag) __asm__("FUN_093a0d5c");
void readCountries(void) __asm__("FUN_09390b74");
int selectDefaultCountry(void) __asm__("FUN_09390be8");
int mostSendSpeechState(SMostOwner *owner, SMostEvent *event, const SMostLoadAnswer *answer) __asm__("FUN_08ef7c18");
int mostSendMetricSystems(SMostOwner *owner, int id) __asm__("FUN_093a0b68");
int mostSendMetricSystem(SMostOwner *owner, int id) __asm__("FUN_093a0be8");
void mostInitSpeller(SMostOwner *owner) __asm__("FUN_08ef2820");

int mostIdle(SMostOwner *owner, SMostEvent *event, const SMostLoadAnswer *answer) __asm__("FUN_093a0dcc");
int mostOnGlobalLoaded(SMostOwner *owner, SMostEvent *event, const SMostLoadAnswer *answer) __asm__("FUN_093a0f18");

static inline int isRestarted(unsigned flags)
{
    return (flags >> 1) & 1;
}

int mostIdle(SMostOwner *owner, SMostEvent *event, const SMostLoadAnswer *answer)
{
    event->m_size = 0;
    owner->m_context->m_9360 = 0;
    owner->m_context->m_9364 = 0;
    clearNames(nameCache);
    if (!isGlobalLoaded)
        return 0;
    if (isRestarted(owner->m_context->m_6948)) {
        owner->m_context->m_6948 &= ~2;
        return 0;
    }
    if (owner->m_context->m_state != FULLY_OPERABLE) {
        navTrace(&mostNotice, s_operable);
        mostSetState(owner, 0, FULLY_OPERABLE, 0);
    }
    setTaskState(1);
    clearTaskFlag(2);
    setTaskFlag(128);
    return 0;
}

int mostOnGlobalLoaded(SMostOwner *owner, SMostEvent *event, const SMostLoadAnswer *answer)
{
    if (answer) {
        switch (answer->m_state) {
        case LOADED:
            navTrace(&mostInfo, s_loaded);
            break;
        case LOADING:
            navTrace(&mostInfo, s_loading);
            mostSetState(owner, 0, LOADING_DATA, 0);
            return 1;
        case REQUESTING:
            navTrace(&mostInfo, s_requesting);
            mostSetState(owner, 0, REQUESTING_DATA, answer->m_progress);
            return 1;
        case CANCELED:
            navTrace(&mostError, s_canceled);
            break;
        default:
            navTrace(&mostError, s_failed, answer->m_state);
            break;
        }
    } else {
        navTrace(&mostError, s_noEvent);
    }
    readCountries();
    selectDefaultCountry();
    if (mostSendSpeechState(owner, event, answer))
        navTrace(&mostError, s_file, 211, 0);
    mostSendMetricSystems(owner, 0);
    mostSendMetricSystem(owner, 0);
    mostInitSpeller(owner);
    isGlobalLoaded = 1;
    return mostIdle(owner, event, 0);
}
