/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostJob.h"

typedef struct SMostScoutTarget {
    char m_0[40];
    short m_amount;
    short m_areas[19];
} SMostScoutTarget;

extern const char s_file[] __asm__("s_0991ac90");
extern const char s_noStart[] __asm__("s_0991ad08");
extern const char s_owner[] __asm__("s_0991ad18");
extern const char s_path[] __asm__("s_0991ad20");
extern const char s_line[] __asm__("s_0991ad7c");
extern const char s_check[] __asm__("s_0991ade4");

int assertFailed(const char *text, const char *file, const char *function, int line) __asm__("FUN_08e787bc");
int readScoutTarget(int segment, SMostScoutTarget *target) __asm__("FUN_08ecb728");
int getAreaNumber(int area) __asm__("FUN_082827ec");

int mostStartLoad(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef9974");
int mostStartAreaLoad(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef99fc");
int mostStartSearch(SMostOwner *owner, SMostEvent *event, const char *name, const short *areas, int amount, int size, int isShort)
    __asm__("FUN_08ef9ac8");
int mostStartTargetSearch(SMostOwner *owner, SMostEvent *event, const char *name, int size, int isShort) __asm__("FUN_08ef9c4c");
int mostStartCheck(SMostOwner *owner, SMostEvent *event, const char *name) __asm__("FUN_08ef9da0");

int mostStartLoad(SMostOwner *owner, SMostEvent *event, const char *name)
{
    SMostJob job;
    initJob(&job, owner, event, name, 1, 3);
    job.m_area = -1;
    job.m_areas[0] = -1;
    job.m_80 = -1;
    job.m_84 = 0x800000;
    job.m_88 = 0x800000;
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_file, 71, s_noStart);
        return -1;
    }
    return 0;
}

int mostStartAreaLoad(SMostOwner *owner, SMostEvent *event, const char *name)
{
    SMostJob job;
    if (!owner)
        assertFailed(s_owner, s_path, 0, 90);
    initJob(&job, owner, event, name, 1, 2);
    job.m_area = getCurrentArea();
    job.m_areas[0] = -1;
    job.m_80 = -1;
    job.m_88 = job.m_84 = owner->m_context->m_9360 ? owner->m_context->m_9360 : 0x1000000;
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_file, 103, s_noStart);
        return -1;
    }
    return 0;
}

int mostStartSearch(SMostOwner *owner, SMostEvent *event, const char *name, const short *areas, int amount, int size, int isShort)
{
    SMostJob job;
    int i;
    if (!owner)
        assertFailed(s_owner, s_path, 0, 127);
    int count = owner->m_context->m_destination.m_54;
    initJob(&job, owner, event, name, 2, 2);
    if (areas && amount > 0) {
        if (amount > 16)
            amount = 16;
        for (i = 0; i < amount; i++)
            job.m_areas[i] = areas[i];
    } else {
        if (count > 16)
            count = 16;
        for (i = 0; i < count; i++)
            job.m_areas[i] = getAreaNumber(((int *)owner->m_context->m_destination.m_56)[i]);
    }
    if (i < count)
        job.m_areas[i] = -1;
    job.m_area = getCurrentArea();
    job.m_80 = 1;
    if (size)
        job.m_84 = size;
    else
        job.m_84 = owner->m_context->m_9364 ? owner->m_context->m_9364 : 5080;
    job.m_88 = isShort ? 0 : 5080;
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_file, 164, s_noStart);
        return -1;
    }
    return 0;
}

int mostStartTargetSearch(SMostOwner *owner, SMostEvent *event, const char *name, int size, int isShort)
{
    SMostScoutTarget target;
    SMostJob job;
    int i;
    if (!owner)
        assertFailed(s_owner, s_path, 0, 180);
    if (readScoutTarget(-2, &target)) {
        navTrace(&mostWarning, s_file, 184, -1);
        return -1;
    }
    if (target.m_amount <= 0)
        return 1;
    initJob(&job, owner, event, name, 2, 2);
    for (i = 0; i < target.m_amount && i < 16; i++)
        job.m_areas[i] = target.m_areas[i];
    if (i < 16)
        job.m_areas[i] = -1;
    job.m_80 = 1;
    if (size)
        job.m_84 = size;
    else
        job.m_84 = owner->m_context->m_9364 ? owner->m_context->m_9364 : 5080;
    job.m_88 = isShort ? 0 : 5080;
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_file, 210, s_noStart);
        return -1;
    }
    return 0;
}

int mostStartCheck(SMostOwner *owner, SMostEvent *event, const char *name)
{
    SMostJob job;
    initJob(&job, owner, event, name, 3, 2);
    if (startJob(jobQueue, &job) != 1) {
        navTrace(&mostError, s_line, 225, s_check);
        return -1;
    }
    return 0;
}
