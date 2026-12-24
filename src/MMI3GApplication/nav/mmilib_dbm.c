/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memset=0x0804b7cc memcpy=0x08049910 strncpy=0x0804b1ac strncmp=0x0804b0cc */
#include "mmilibJobPage.h"

typedef struct SMostJob SMostJob;
struct SMostJob {
    void *m_owner;
    SMostEvent *m_event;
    char m_name[16];
    int m_kind;
    short m_area;
    short m_areas[16];
    STmcPosition m_position;
    int m_size;
    short m_layer;
    int m_parts;
    int m_options;
    char m_file[32];
    int m_flags;
    int m_offset;
};

typedef struct SMostJobQueue SMostJobQueue;
struct SMostJobQueue {
    SMostJob m_jobs[20];
    int m_count;
    int m_part;
    int m_isRunning;
    int m_isCanceled;
};

enum EMostJob {
    LOAD_CHUNK = 1,
    LOAD_CHUNKS,
    LOAD_LOCAL_AREA,
    LOAD_POSITION,
    INSTALL_DATABASE,
    UPDATE_SYSTEM,
    LOAD_POI_BLOCK,
    LOAD_POI_INDEX,
    INSTALL_VOICE,
    CHECK_VOICE
};

enum { JOB_IDLE, JOB_DONE = 4, JOB_FAILED };

extern const char s_line[] __asm__("s_09a1f014");
extern const char s_queue[] __asm__("s_09a1f084");
extern const char s_file[] __asm__("s_09a1f088");
extern const char s_job[] __asm__("s_09a1f0dc");
extern const char s_full[] __asm__("s_09a1f0e0");
extern const char s_newJob[] __asm__("s_09a1f0f4");
extern const char s_areas[] __asm__("s_09a1f11c");
extern const char s_noText[] __asm__("s_09a1f120");
extern const char s_canceled[] __asm__("s_09a1f124");
extern const char s_unknown[] __asm__("s_09a1f144");
extern const char s_start[] __asm__("s_09a1f158");
extern const char s_failed[] __asm__("s_09a1f168");
extern const char s_result[] __asm__("s_09a1f188");
extern const char s_name[] __asm__("s_09a1f19c");
extern const char s_removed[] __asm__("s_09a1f1a4");

void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
int strncmp(const char *first, const char *second, unsigned size);
int assertFailed(const char *condition, const char *file, int level, int line) __asm__("FUN_08e787bc");
int cancelDatabaseJob(short level) __asm__("FUN_08ebc958");
int breakDatabaseJob(void) __asm__("FUN_08ebca54");
int getInsertedCd(int *isAsynchronous, int *part) __asm__("FUN_08ebcb18");
int getDatabaseJobState(void) __asm__("FUN_08ebcc00");
int loadLocalArea(short chunk) __asm__("FUN_08ebcdec");
int loadPosition(STmcPosition position, int mode, short layer, unsigned sections, unsigned options) __asm__("FUN_08ebce90");
int installDatabase(int from, int to, const char *name) __asm__("FUN_08ebcf0c");
int installVoice(const char *name, int mode) __asm__("FUN_08ebcf70");
int updateSystem(const char *version) __asm__("FUN_08ebcfd0");
int loadChunk(int group, int chunk, int layer, int parts, int options) __asm__("FUN_08ebd734");
int loadChunks(int group, int count, const short *chunks, int layer, int parts, int options) __asm__("FUN_08ebda98");
int loadPoiIndex(const char *name) __asm__("FUN_08ebdd24");
int loadPoiBlock(const char *name, int offset, int size) __asm__("FUN_08ebdda8");
int waitForSpeech(int time, int mode) __asm__("FUN_09392368");

void initJob(SMostJob *job, void *owner, SMostEvent *event, const char *name, int kind, int flags) __asm__("FUN_093901f4");
int startJob(SMostJobQueue *queue, const SMostJob *job) __asm__("FUN_09390308");
short countAreas(const short *areas) __asm__("FUN_093903e0");
int dropJob(SMostJobQueue *queue) __asm__("FUN_09390430");
int handleJobs(SMostJobQueue *queue) __asm__("FUN_093904a4");
int cancelJob(SMostJobQueue *queue, SMostEvent *event, const char *name) __asm__("FUN_09390974");

static inline int isShown(const SMostJob *job)
{
    return !(job->m_flags & 4);
}

static inline void initPage(SMostJobPage *page, const SMostJob *job)
{
    page->m_kind = 15;
    page->m_event = *(short *)((char *)job->m_event + 20);
    memcpy(page->m_job, job->m_name, 16);
}

void initJob(SMostJob *job, void *owner, SMostEvent *event, const char *name, int kind, int flags)
{
    int isInvalid = !job || !name;
    if (isInvalid) {
        navTrace(&mostError, s_line, 109, -1);
        return;
    }
    memset(job, 0, sizeof(SMostJob));
    job->m_owner = owner;
    job->m_event = event;
    job->m_kind = kind;
    job->m_size = -1;
    job->m_flags = flags;
    job->m_position = tmcNoPosition;
    job->m_layer = 1;
    job->m_parts = 0;
    job->m_area = -1;
    job->m_options = 0;
    strncpy(job->m_name, name, 16);
    for (int i = 0; i < 16; i++)
        job->m_areas[i] = -1;
}

int startJob(SMostJobQueue *queue, const SMostJob *job)
{
    if (!queue)
        assertFailed(s_queue, s_file, 0, 150);
    if (!job)
        assertFailed(s_job, s_file, 0, 151);
    if (queue->m_count > 19) {
        navTrace(&mostNotice, s_full);
        return 0;
    }
    navTrace(&mostInfo, s_newJob, job->m_name, job->m_kind, job->m_area, job->m_areas[0], job->m_layer, job->m_parts,
        job->m_options);
    SMostJob *target = &queue->m_jobs[queue->m_count++];
    memcpy(target, job, sizeof(SMostJob));
    return 1;
}

short countAreas(const short *areas)
{
    if (!areas)
        assertFailed(s_areas, s_file, 0, 180);
    int i;
    for (i = 0; i < 16 && areas[i] != -1; i++)
        ;
    return i;
}

int dropJob(SMostJobQueue *queue)
{
    if (!queue)
        assertFailed(s_queue, s_file, 0, 584);
    if (queue->m_count > 0) {
        for (int i = 1; i < queue->m_count; i++)
            memcpy(&queue->m_jobs[i - 1], &queue->m_jobs[i], sizeof(SMostJob));
        queue->m_count--;
    }
    return queue->m_count;
}

int handleJobs(SMostJobQueue *queue)
{
    int isAsynchronous;
    int part;
    if (!queue)
        assertFailed(s_queue, s_file, 0, 197);
    int result = 0;
    if (queue->m_count > 0) {
        SMostJob *job = &queue->m_jobs[0];
        int state = getDatabaseJobState();
        if (!getInsertedCd(&isAsynchronous, &part))
            part = -1;
        if (!queue->m_isCanceled && part != queue->m_part && isAsynchronous == 1) {
            SMostJobPage page;
            initPage(&page, job);
            page.m_state = 0;
            page.m_value = part;
            strncpy(page.m_text, s_noText, 16);
            queue->m_part = part;
            if (part >= 0) {
                page.m_state = 2;
                showDetail(job->m_owner, &page);
            } else {
                page.m_state = 1;
                showDetail(job->m_owner, &page);
            }
        }
        if (queue->m_isCanceled) {
            if (state == JOB_FAILED || state == JOB_IDLE || state == JOB_DONE) {
                queue->m_part = -1;
                navTrace(&mostInfo, s_canceled, job->m_name);
                if (isShown(job)) {
                    SMostJobPage page;
                    initPage(&page, job);
                    page.m_state = 3;
                    page.m_value = state;
                    strncpy(page.m_text, s_noText, 16);
                    showDetail(job->m_owner, &page);
                }
                queue->m_isRunning = 0;
                result = 3;
                dropJob(queue);
                if (state != JOB_IDLE)
                    breakDatabaseJob();
                queue->m_isCanceled = 0;
            }
        } else {
            if (!queue->m_isRunning) {
                if (state == JOB_IDLE || state == JOB_DONE || state == JOB_FAILED) {
                    int started = -1;
                    waitForSpeech(200, 2);
                    switch (job->m_kind) {
                    case LOAD_CHUNK:
                        started = loadChunk(job->m_area, job->m_areas[0], job->m_layer, job->m_parts, job->m_options);
                        break;
                    case LOAD_CHUNKS:
                        started = loadChunks(job->m_area, countAreas(job->m_areas), job->m_areas, job->m_layer, job->m_parts,
                            job->m_options);
                        break;
                    case LOAD_LOCAL_AREA:
                        started = loadLocalArea(-1);
                        break;
                    case LOAD_POSITION: {
                        STmcPosition position = job->m_position;
                        started = loadPosition(position, job->m_size, job->m_layer, job->m_parts, job->m_options);
                        break;
                    }
                    case INSTALL_DATABASE:
                        started = installDatabase(1, 0x10000, 0);
                        break;
                    case UPDATE_SYSTEM:
                        started = updateSystem(job->m_file);
                        break;
                    case INSTALL_VOICE:
                        started = installVoice(job->m_file, 0);
                        break;
                    case CHECK_VOICE:
                        started = installVoice(job->m_file, 1);
                        break;
                    case LOAD_POI_BLOCK:
                        started = loadPoiBlock(job->m_file, job->m_offset, job->m_size);
                        break;
                    case LOAD_POI_INDEX:
                        started = loadPoiIndex(job->m_file);
                        break;
                    default:
                        navTrace(&mostNotice, s_unknown, job->m_kind);
                        break;
                    }
                    SMostJobPage page;
                    initPage(&page, job);
                    page.m_state = -1;
                    page.m_value = 4;
                    strncpy(page.m_text, s_noText, 16);
                    if (started > 0) {
                        queue->m_isRunning = 1;
                        navTrace(&mostInfo, s_start, job->m_name);
                        if (isShown(job)) {
                            page.m_state = 1;
                            showDetail(job->m_owner, &page);
                        }
                    } else if (started < 0) {
                        queue->m_part = -1;
                        navTrace(&mostWarning, s_failed);
                        if (isShown(job)) {
                            page.m_state = -1;
                            showDetail(job->m_owner, &page);
                        }
                        dropJob(queue);
                    } else {
                        queue->m_part = -1;
                        if (isShown(job)) {
                            page.m_state = 0;
                            showDetail(job->m_owner, &page);
                        }
                        dropJob(queue);
                    }
                    result = 1;
                }
                state = getDatabaseJobState();
            }
            if (queue->m_isRunning && (state == JOB_DONE || state == JOB_FAILED)) {
                navTrace(&mostInfo, s_result, job->m_name, state);
                if (isShown(job)) {
                    SMostJobPage page;
                    initPage(&page, job);
                    page.m_state = state == JOB_DONE ? 0 : -1;
                    page.m_value = state;
                    strncpy(page.m_text, s_noText, 16);
                    showDetail(job->m_owner, &page);
                }
                queue->m_isRunning = 0;
                result = 2;
                dropJob(queue);
                breakDatabaseJob();
            }
        }
    }
    return result;
}

int cancelJob(SMostJobQueue *queue, SMostEvent *event, const char *name)
{
    if (!queue)
        assertFailed(s_queue, s_file, 0, 514);
    if (!name)
        assertFailed(s_name, s_file, 0, 515);
    for (int i = 0; i < queue->m_count; i++) {
        if (queue->m_jobs[i].m_event == event && !strncmp(queue->m_jobs[i].m_name, name, 16)) {
            if (i == 0 && queue->m_isRunning) {
                cancelDatabaseJob(2);
                queue->m_isCanceled = 1;
            } else {
                navTrace(&mostInfo, s_removed, queue->m_jobs[0].m_name);
                int isJobShown = !(queue->m_jobs[i].m_flags & 4);
                SMostJob *job = &queue->m_jobs[i];
                if (isJobShown) {
                    SMostJobPage page;
                    initPage(&page, job);
                    page.m_state = -1;
                    page.m_value = 5;
                    strncpy(page.m_text, s_noText, 16);
                    showDetail(job->m_owner, &page);
                }
                for (i++; i < queue->m_count; i++)
                    memcpy(&queue->m_jobs[i - 1], &queue->m_jobs[i], sizeof(SMostJob));
                queue->m_count--;
            }
            return 1;
        }
    }
    return 0;
}
