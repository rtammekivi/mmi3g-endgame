/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 strncpy=0x0804b1ac strcpy=0x08048cd0 */
#include "mmilibJobPage.h"

typedef struct SMostFile SMostFile;
struct SMostFile {
    char m_path[128];
    char m_handle[20];
    int m_size;
};

typedef struct SMostFileJob SMostFileJob;
struct SMostFileJob {
    void *m_owner;
    SMostEvent *m_event;
    char m_name[16];
    char m_path[128];
    char m_handle[20];
    int m_size;
    int m_176;
    int m_value;
    void *m_target;
    int m_limit;
};

typedef struct SMostFileJobs SMostFileJobs;
struct SMostFileJobs {
    SMostFileJob m_jobs[5];
    int m_count;
    int m_isCanceled;
    int m_isRunning;
};

typedef struct SCdIterator SCdIterator;
struct SCdIterator {
    int m_0[13];
};

typedef struct SCdDirectory SCdDirectory;
struct SCdDirectory {
    int m_0[5];
};

enum { SECTOR = 2048, FILE_USER = 4 };
enum EMessageState { MESSAGE_IDLE, MESSAGE_3 = 3, MESSAGE_DONE, MESSAGE_FAILED };
enum EFileResult { FILE_FAILED = -1, FILE_DONE, FILE_CANCELED, FILE_LOST, FILE_NOT_STARTED, FILE_BUSY = 5 };

extern SMostFileJobs fileJobs __asm__("d_09d95f5c");
extern const char s_full[] __asm__("s_09a1f1c8");
extern const char s_noText[] __asm__("s_09a1f1dc");
extern const char s_noRoot[] __asm__("s_09a1f1e0");
extern const char s_noIterator[] __asm__("s_09a1f1fc");
extern const char s_noPattern[] __asm__("s_09a1f218");
extern const char s_noFile[] __asm__("s_09a1f240");
extern const char s_noHandle[] __asm__("s_09a1f264");

void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
int startReading(int user, const void *handle, int offset, void *target, int size, int mode, int *signal)
    __asm__("FUN_08e8bbd0");
unsigned getMessageState(int user, int *error) __asm__("FUN_08e8bcc0");
int openCdRoot(SCdDirectory *root) __asm__("FUN_08e8bf1c");
int openNavCdDirectory(SCdIterator *iterator, int disc) __asm__("FUN_08e8bfcc");
int getCdFileInfo(const void *handle, int a, int b, int c, int *size, void *info) __asm__("FUN_08e8c130");
void setCdPattern(SCdIterator *iterator, const char *pattern) __asm__("FUN_08e8c4f0");
int findNextCdFile(SCdIterator *iterator, char *name, int size) __asm__("FUN_08e8c790");
int findCdFile(SCdIterator *iterator, void *handle, const char *path) __asm__("FUN_08e8cb34");

int initFileJob(SMostFileJob *job, void *owner, SMostEvent *event, const char *name, const SMostFile *file, int a, int value,
    void *target, int limit) __asm__("FUN_09390e18");
int startFileJob(const SMostFileJob *job) __asm__("FUN_09390ebc");
int dropFileJob(void) __asm__("FUN_09390f14");
int handleFileJobs(void) __asm__("FUN_09390f74");
int findFile(SMostFile *file, const char *name, int isPattern) __asm__("FUN_093910f4");

int initFileJob(SMostFileJob *job, void *owner, SMostEvent *event, const char *name, const SMostFile *file, int a, int value,
    void *target, int limit)
{
    memset(job, 0, sizeof(SMostFileJob));
    if (file->m_size > limit)
        return -1;
    job->m_owner = owner;
    job->m_event = event;
    job->m_176 = a;
    job->m_value = value;
    strcpy(job->m_path, file->m_path);
    memcpy(job->m_handle, file->m_handle, 20);
    job->m_size = file->m_size;
    job->m_limit = limit;
    job->m_target = target;
    strncpy(job->m_name, name, 16);
    return 0;
}

int startFileJob(const SMostFileJob *job)
{
    if (fileJobs.m_count > 4) {
        navTrace(&mostNotice, s_full);
        return -1;
    }
    memcpy(&fileJobs.m_jobs[fileJobs.m_count++], job, sizeof(SMostFileJob));
    return 0;
}

int dropFileJob(void)
{
    if (fileJobs.m_count > 0) {
        for (int i = 1; i < fileJobs.m_count; i++)
            memcpy(&fileJobs.m_jobs[i - 1], &fileJobs.m_jobs[i], sizeof(SMostFileJob));
        fileJobs.m_count--;
    }
    return fileJobs.m_count;
}

static inline int roundUp(int size)
{
    return size % SECTOR ? size / SECTOR * SECTOR + SECTOR : size;
}

int handleFileJobs(void)
{
    SMostJobPage page;
    int error;
    if (fileJobs.m_count <= 0)
        return 0;
    int result = FILE_BUSY;
    unsigned state = getMessageState(FILE_USER, &error);
    if (error)
        result = FILE_FAILED;
    if (!fileJobs.m_isRunning && !fileJobs.m_isCanceled) {
        switch (state) {
        case MESSAGE_IDLE:
        case MESSAGE_DONE:
        case MESSAGE_FAILED: {
            int size = roundUp(fileJobs.m_jobs[0].m_size);
            if (!startReading(FILE_USER, fileJobs.m_jobs[0].m_handle, 0, fileJobs.m_jobs[0].m_target, size, 0, 0))
                fileJobs.m_isRunning = 1;
            else
                result = FILE_NOT_STARTED;
        }
        }
    } else {
        switch (state) {
        case MESSAGE_3:
            if (fileJobs.m_isCanceled)
                break;
        case MESSAGE_IDLE:
            result = FILE_LOST;
            break;
        case MESSAGE_DONE:
            result = FILE_DONE;
            break;
        case MESSAGE_FAILED:
            result = FILE_FAILED;
            break;
        }
    }
    if (result != FILE_BUSY) {
        if (fileJobs.m_isCanceled)
            result = FILE_CANCELED;
        do {
            page.m_kind = 16;
            page.m_event = *(short *)((char *)fileJobs.m_jobs[0].m_event + 20);
            memcpy(page.m_job, fileJobs.m_jobs[0].m_name, 16);
            page.m_state = result;
            page.m_value = fileJobs.m_jobs[0].m_value;
            strncpy(page.m_text, s_noText, 16);
            showDetail(fileJobs.m_jobs[0].m_owner, &page);
            dropFileJob();
            fileJobs.m_isRunning = 0;
        } while (fileJobs.m_isCanceled && fileJobs.m_count);
    }
    return 0;
}

int findFile(SMostFile *file, const char *name, int isPattern)
{
    SCdIterator iterator;
    SCdDirectory root;
    int info;
    if (openCdRoot(&root)) {
        navTrace(&mostNotice, s_noRoot);
        return -1;
    }
    if (openNavCdDirectory(&iterator, 0)) {
        navTrace(&mostNotice, s_noIterator);
        return -1;
    }
    if (isPattern) {
        setCdPattern(&iterator, name);
        if (findNextCdFile(&iterator, file->m_path, sizeof(file->m_path))) {
            navTrace(&mostNotice, s_noPattern, name);
            return -1;
        }
    } else {
        strncpy(file->m_path, name, sizeof(file->m_path));
    }
    if (findCdFile(&iterator, file->m_handle, file->m_path)) {
        navTrace(&mostNotice, s_noFile, name);
        return -1;
    }
    if (getCdFileInfo(file->m_handle, 0, 0, 0, &file->m_size, &info)) {
        navTrace(&mostNotice, s_noHandle);
        return -1;
    }
    return 0;
}
