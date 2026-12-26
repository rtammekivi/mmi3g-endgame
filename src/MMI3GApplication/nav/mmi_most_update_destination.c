/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "mmiMostJob.h"

typedef struct SMostDetailPage {
    int m_0;
    char m_name[16];
    int m_20[4];
    int m_state;
    int m_result;
} SMostDetailPage;

typedef struct SMostChunks {
    short m_amount;
    short m_chunks[19];
} SMostChunks;

enum { LOAD_EVENT = 15, OFF_MAP = -2, MAX_CHUNKS = 16, ANY_NAME = 0x3ffff };
enum { UPDATE_IS_DONE = 1, UPDATE_HAS_JOB = 8, UPDATE_HAS_NAMES = 16 };
enum { STATE_CHANGED = 1, STATE_KEPT };

extern const char s_file[] __asm__("s_09a20a5c");
extern const char s_updateLocation[] __asm__("s_09a20b68");
extern const SMostDetailPage locationPage __asm__("s_09a20b7c");
extern const char s_step[] __asm__("s_09a20ba8");
extern const char s_valid[] __asm__("s_09a20cc4");
extern const char s_wasValid[] __asm__("s_09a20cd8");
extern const SMostDetailPage eventPage __asm__("s_09a20ce8");
extern const char s_destinationEvent[] __asm__("s_09a20d14");
extern const char s_line[] __asm__("s_09a20d24");
extern const char s_noJob[] __asm__("s_09a20d84");
extern const char s_offMap[] __asm__("s_09a20d94");
extern const char s_noNames[] __asm__("s_09a20d9c");
extern const STmcPosition noPosition __asm__("d_0943586c");

void *memcpy(void *target, const void *source, unsigned size);
int showDetail(SMostOwner *owner, const SMostDetailPage *page) __asm__("FUN_0938d238");
void getDestination(STmcPosition *position, int *id, short *chunk, SMostChunks *chunks, int *time) __asm__("FUN_08ebcd60");
int openShortNames(void *list, const short *names, int count) __asm__("FUN_08f480b0");
int xacNameId(unsigned kind, int area, int number) __asm__("FUN_082828dc");
int mostReadGeoPosition(STmcPosition *position, const SMostLocation *location) __asm__("FUN_08ef191c");

int mostUpdateDestination(SMostOwner *owner, SMostEvent *event, SMostEvent *answer) __asm__("FUN_09397630");

static inline int isMissing(unsigned flags, int bit)
{
    return !((flags >> bit) & 1);
}

int mostUpdateDestination(SMostOwner *owner, SMostEvent *event, SMostEvent *answer)
{
    STmcPosition found;
    SMostJob job;
    STmcPosition position = noPosition;
    short chunk;
    SMostChunks chunks;
    SMostDetailPage page = eventPage;
    SMostDetailPage detail = locationPage;
    memcpy(page.m_name, *(const char **)event, sizeof(page.m_name));
    if (answer) {
        if (answer->m_kind == LOAD_EVENT) {
            switch (mostCheckAnswer(owner, answer)) {
            case 0:
                break;
            case 1:
            case 2:
            case 3:
                return 1;
            default:
                owner->m_context->m_searchState = 0;
                page.m_result = -1;
                showDetail(owner, &page);
                return -4;
            }
        }
    } else {
        owner->m_context->m_searchState &= ~(UPDATE_IS_DONE | UPDATE_HAS_JOB);
    }
    if (isMissing(owner->m_context->m_searchState, 3)) {
        owner->m_context->m_searchState &= ~UPDATE_HAS_NAMES;
        owner->m_context->m_searchState |= UPDATE_HAS_JOB;
        owner->m_context->m_9364 |= 384;
        initJob(&job, owner, event, s_destinationEvent, 4, 2);
        mostReadGeoPosition(&found, &owner->m_context->m_location);
        job.m_position = found;
        job.m_hasPosition = 1;
        job.m_84 = 456;
        job.m_88 = 5080;
        if (startJob(jobQueue, &job) != 1) {
            navTrace(&mostError, s_line, 736, s_noJob);
            return -4;
        }
        return 0;
    }
    if (isMissing(owner->m_context->m_searchState, 4)) {
        owner->m_context->m_searchState |= UPDATE_HAS_NAMES;
        getDestination(&position, 0, &chunk, &chunks, 0);
        if (chunk == OFF_MAP) {
            navTrace(&mostError, s_line, 749, s_offMap);
            return -2;
        }
        if (chunks.m_amount > MAX_CHUNKS) {
            navTrace(&mostNotice, s_file, 752, chunks.m_amount);
            chunks.m_amount = MAX_CHUNKS;
        }
        if (openShortNames(owner->m_context->m_2988, chunks.m_chunks, chunks.m_amount)) {
            navTrace(&mostError, s_line, 754, s_noNames);
            return -3;
        }
        int i;
        for (i = 0; i < chunks.m_amount; i++)
            owner->m_context->m_destination.m_56[i] = xacNameId(0x80000000, chunks.m_chunks[i], ANY_NAME);
        owner->m_context->m_destination.m_54 = i;
        navTrace(&mostDebug, s_step, s_updateLocation, s_valid);
        page.m_state = STATE_CHANGED;
        showDetail(owner, &detail);
        return 0;
    }
    navTrace(&mostDebug, s_step, s_updateLocation, s_wasValid);
    page.m_state = STATE_KEPT;
    showDetail(owner, &detail);
    return 0;
}
