/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "kdvData.h"

enum { FIRST_JOB = 65, JOB_COUNT = 50, JOB_LIST_COUNT = 4, JOB_POINT_COUNT = 1000 };

enum { JOB_IS_USED, JOB_HAS_START, JOB_HAS_END };

enum EJobResult {
    JOB_NO_DATA = -11,
    JOB_INVALID_NUMBER = -12,
    JOB_NOT_USED = -13,
    JOB_NO_POINT = -14,
    JOB_NO_START = -15,
    JOB_NO_END = -16,
    JOB_NONE_FREE = -17,
    JOB_NO_LIST = -18,
    JOB_INVALID_LIST = -20,
    JOB_NO_LIST_FREE = -21,
    JOB_INVALID_INDEX = -22,
    JOB_LIST_IS_FULL = -23
};

struct SKdvJobStatistics {
    int m_values[15];
    int m_count;
    int m_unknown64;
};

extern SNavMutex jobMutex __asm__("d_09d297c0");
extern SKdvJobStatistics s_jobStatistics __asm__("d_09d2977c");
extern char s_isJobActive __asm__("d_09d297bc");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);

int prepareMutex(SNavMutex *mutex) __asm__("FUN_08e88e3c");
int lockMutexFor(SNavMutex *mutex, int timeout) __asm__("FUN_08e88eec");
void releaseMutex(SNavMutex *mutex) __asm__("FUN_08e88ea8");
int reportJob(int line, int result) __asm__("FUN_08ecfe58");
void clearJob(SKdvJob *job) __asm__("FUN_08ecff78");
int writeJobEnd(int number, const SKdvJobPoint *point, int isStart) __asm__("FUN_08ecfe8c");
void initJobs(SKdvJob *jobs) __asm__("FUN_08ecffb4");
int acquireJob() __asm__("FUN_08ed0050");
int releaseJob(int number) __asm__("FUN_08ed00f4");
int readJobPoint(int number, int index, SKdvJobPoint *point) __asm__("FUN_08ed0208");
int addJobPoint(int number, const SKdvJobPoint *point) __asm__("FUN_08ed0438");
int jobPointCount(int number) __asm__("FUN_08ed05d0");
int writeJobPoint(int number, int index, const SKdvJobPoint *point) __asm__("FUN_08ed068c");
int writeJobStatistics(const SKdvJobStatistics *statistics) __asm__("FUN_08ed0820");

static inline int isOutside(int index, int count)
{
    return (index < 0) | (index >= count);
}

static inline int acquireList(SKdvData *data)
{
    int result = JOB_NO_LIST_FREE;
    prepareMutex(&jobMutex);
    lockMutex(&jobMutex);
    for (int i = 0; i < JOB_LIST_COUNT; i++)
        if (data->m_jobPointLists[i].m_count == -1) {
            data->m_jobPointLists[i].m_count = 0;
            result = i;
            break;
        }
    unlockMutex(&jobMutex);
    return reportJob(149, result);
}

static inline int releaseList(SKdvData *data, unsigned list)
{
    if (list < JOB_LIST_COUNT) {
        data->m_jobPointLists[list].m_count = -1;
        return 0;
    }
    return reportJob(122, JOB_INVALID_LIST);
}

static inline int readListPoint(SKdvData *data, int list, int index, SKdvJobPoint *point)
{
    if (isOutside(index, data->m_jobPointLists[list].m_count))
        return reportJob(179, JOB_INVALID_INDEX);
    *point = data->m_jobPointLists[list].m_points[index];
    return 0;
}

static inline int writeListPoint(SKdvData *data, int list, int index, const SKdvJobPoint *point)
{
    if (isOutside(index, data->m_jobPointLists[list].m_count))
        return reportJob(201, JOB_INVALID_INDEX);
    data->m_jobPointLists[list].m_points[index] = *point;
    return 0;
}

static inline int addListPoint(SKdvData *data, int list, const SKdvJobPoint *point)
{
    unsigned count = data->m_jobPointLists[list].m_count;
    if (count >= JOB_POINT_COUNT)
        return reportJob(224, JOB_LIST_IS_FULL);
    data->m_jobPointLists[list].m_points[count] = *point;
    count++;
    data->m_jobPointLists[list].m_count = count;
    return count;
}

int writeJobEnd(int number, const SKdvJobPoint *point, int isStart)
{
    if (!point)
        return reportJob(245, JOB_NO_POINT);
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(251, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(257, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(263, JOB_NOT_USED);
    if (isStart) {
        job->m_flags.set(JOB_HAS_START);
        job->m_start = *point;
    } else {
        job->m_flags.set(JOB_HAS_END);
        job->m_end = *point;
    }
    return 0;
}

void initJobs(SKdvJob *jobs)
{
    prepareMutex(&jobMutex);
    lockMutexFor(&jobMutex, -1);
    unsigned i;
    for (i = 0; i < JOB_COUNT; i++)
        clearJob(&jobs[i]);
    SKdvJobPointList *lists = (SKdvJobPointList *)&jobs[JOB_COUNT];
    for (i = 0; i < JOB_LIST_COUNT; i++)
        lists[i].m_count = -1;
    memset(&s_jobStatistics, 0, sizeof(s_jobStatistics));
    s_isJobActive = 0;
    releaseMutex(&jobMutex);
}

int acquireJob()
{
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(360, JOB_NO_DATA);
    SKdvJob *job = data->m_jobs;
    int result = JOB_NONE_FREE;
    prepareMutex(&jobMutex);
    lockMutex(&jobMutex);
    for (unsigned number = FIRST_JOB; number < FIRST_JOB + JOB_COUNT; number++, job++)
        if (job->m_flags.isMissing(JOB_IS_USED)) {
            job->m_flags.set(JOB_IS_USED);
            result = number;
            break;
        }
    unlockMutex(&jobMutex);
    return reportJob(380, result);
}

int releaseJob(int number)
{
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(398, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(404, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(410, JOB_NOT_USED);
    int list = job->m_list;
    prepareMutex(&jobMutex);
    lockMutex(&jobMutex);
    clearJob(job);
    unlockMutex(&jobMutex);
    int result = 0;
    if (list >= 0)
        result = releaseList(data, list);
    return reportJob(425, result);
}

int readJobPoint(int number, int index, SKdvJobPoint *point)
{
    if (!point)
        return reportJob(555, JOB_NO_POINT);
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(561, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(567, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(573, JOB_NOT_USED);
    if (index == 0) {
        if (job->m_flags.isMissing(JOB_HAS_START))
            return reportJob(581, JOB_NO_START);
        *point = job->m_start;
        return 0;
    }
    if (index == 1) {
        if (job->m_flags.isMissing(JOB_HAS_END))
            return reportJob(592, JOB_NO_END);
        *point = job->m_end;
        return 0;
    }
    int list = job->m_list;
    if (list >= 0)
        return reportJob(600, readListPoint(data, list, index - 2, point));
    return reportJob(603, JOB_NO_LIST);
}

int addJobPoint(int number, const SKdvJobPoint *point)
{
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(476, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(482, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(488, JOB_NOT_USED);
    int list = job->m_list;
    if (list < 0) {
        list = acquireList(data);
        if (list < 0)
            return reportJob(497, list);
        job->m_list = list;
    }
    return reportJob(502, addListPoint(data, list, point));
}

int jobPointCount(int number)
{
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(518, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(524, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(530, JOB_NOT_USED);
    int count = 2;
    int list = job->m_list;
    if (list >= 0 && data->m_jobPointLists[list].m_count > 0)
        count = data->m_jobPointLists[list].m_count + 2;
    return count;
}

int writeJobPoint(int number, int index, const SKdvJobPoint *point)
{
    if (!point)
        return reportJob(613, JOB_NO_POINT);
    if ((unsigned)(number - FIRST_JOB) >= JOB_COUNT)
        return reportJob(619, JOB_INVALID_NUMBER);
    SKdvData *data = kdvData();
    if (!data)
        return reportJob(625, JOB_NO_DATA);
    SKdvJob *job = &data->m_jobs[number - FIRST_JOB];
    if (job->m_flags.isMissing(JOB_IS_USED))
        return reportJob(631, JOB_NOT_USED);
    if (index == 0)
        return reportJob(637, writeJobEnd(number, point, 1));
    if (index == 1)
        return reportJob(643, writeJobEnd(number, point, 0));
    int list = job->m_list;
    if (list >= 0)
        return reportJob(648, writeListPoint(data, list, index - 2, point));
    return reportJob(651, JOB_NO_LIST);
}

int writeJobStatistics(const SKdvJobStatistics *statistics)
{
    if (!statistics)
        return -1;
    int count = s_jobStatistics.m_count;
    s_jobStatistics = *statistics;
    s_jobStatistics.m_count = count + 1;
    return 0;
}
