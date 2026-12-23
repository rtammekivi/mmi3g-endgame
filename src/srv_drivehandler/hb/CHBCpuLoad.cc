/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CHBThreadLoadListC1Ev=0x08057998 _ZN19CHBThreadInfoVectorC1Ev=0x080589c8 _ZN19CHBThreadInfoVectorD1Ev=0x08058a78 _ZN19CHBThreadLoadResultC1Ev=0x0805a794 _ZN19CHBThreadLoadResultD1Ev=0x0805a7c4 _ZN10CHBCpuLoadC1EPF19CHBThreadInfoVectorvEtt=0x08057b4c _ZN9CIODeviceC1Ev=0x080568bc _ZN9CIODeviceD1Ev=0x080568d4 */
#include "CHBCpuLoad.h"
#include "CIODevice.h"

struct CHBDirectory;

struct CHBDirectoryEntry {
    char m_0[20];
    char m_name[1];
};

struct CHBProcessImage {
    char m_0[8];
    char m_path[1032];
};

struct CHBProcessStatus {
    int m_processId;
    int m_threadId;
    char m_8[48];
    unsigned char m_priority;
    unsigned char m_57;
    unsigned char m_policy;
    char m_59[165];
};

extern "C" {
int ClockTime(int id, const unsigned long long *next, unsigned long long *old);
int ClockId(int process, int thread);
void qsort(void *data, unsigned count, unsigned size, int (*compare)(const void *a, const void *b));
int sprintf(char *text, const char *format, ...);
char *strrchr(const char *text, int c);
CHBDirectory *opendir(const char *path);
CHBDirectoryEntry *readdir(CHBDirectory *directory);
int closedir(CHBDirectory *directory);
int atoi(const char *text);
}

enum { CLOCK_MONOTONIC = 2, GET_IMAGE = 0x40100803, GET_THREAD_STATUS = 0xc0e00807 };

void hbSleep(unsigned milliseconds) __asm__("FUN_0805710c");
int hbCompareLoad(const void *a, const void *b) __asm__("FUN_0805a8dc");
extern const char addressSpacePath[] __asm__("s_08077738");
extern const char processDead[] __asm__("s_08077744");
extern const char priorityFormat[] __asm__("s_0807774c");
extern const char processDirectory[] __asm__("s_08077754");
extern const char threadNameFormat[] __asm__("s_08077b68");

void CHBCpuLoad::measureTotal(float *load, int restart)
{
    unsigned long long now = 0;
    unsigned long long idle = 0;
    ClockTime(CLOCK_MONOTONIC, 0, &now);
    ClockTime(m_idleClock, 0, &idle);
    *load = (float)(idle - m_idleStartTime) * 100.0 / (float)(now - m_totalStartTime);
    if (restart)
        restartTotal();
}

CHBCpuLoad::CHBCpuLoad(ThreadSource source, unsigned short capacity, unsigned short delay)
    : m_source(source), m_startTime(0), m_totalStartTime(0), m_idleStartTime(0), m_idleClock(ClockId(1, 1)),
      m_capacity(capacity), m_delay(delay)
{
}

void CHBCpuLoad::addProcessData(CHBThreadLoadResultList &results)
{
    CHBProcessImage image;
    CHBProcessStatus status;
    char path[1028];
    int index = results.count();
    CIODevice device;
    while (index-- > 0) {
        hbSleep(m_delay / 2);
        CHBThreadLoadResult &result = results.at(index);
        sprintf(path, addressSpacePath, result.m_processId);
        result.m_processName = processDead;
        if (device.open(path, 1)) {
            if (device.devctl(GET_IMAGE, &image, sizeof image, 0, -1)) {
                const char *name = strrchr(image.m_path, '/');
                if (name != 0)
                    name++;
                else
                    name = image.m_path;
                result.m_processName = name;
            }
            status.m_threadId = result.m_threadId;
            if (device.devctl(GET_THREAD_STATUS, &status, sizeof status, 0, -1)) {
                char policy = '?';
                if (status.m_policy == 1)
                    policy = 'f';
                else if (status.m_policy == 2)
                    policy = 'r';
                else if (status.m_policy == 4)
                    policy = 's';
                result.m_priority.format(priorityFormat, status.m_priority, policy);
            }
            device.close();
        }
    }
}

void CHBCpuLoad::finish(CHBThreadLoadResultList &results, int count)
{
    if (m_loads.count() > 0) {
        unsigned long long now = 0;
        ClockTime(CLOCK_MONOTONIC, 0, &now);
        unsigned long long elapsed = now - m_startTime;
        int index = m_loads.count();
        while (index-- > 0) {
            CHBThreadLoad &load = m_loads.at(index);
            unsigned long long time = load.m_time;
            if (ClockTime(load.m_clock, 0, &time) != -1) {
                float percent = (float)(time - load.m_time) * 100.0 / (float)elapsed;
                load.m_load = percent <= 100.0f ? percent : 0.0f;
            }
        }
        hbSleep(m_delay);
        collect(results, count);
        addProcessData(results);
    }
}

void CHBCpuLoad::start()
{
    if (m_source != 0) {
        m_threads = m_source();
        hbSleep(m_delay);
    }
    m_loads.clear();
    m_loads.reserve(m_capacity);
    CHBDirectory *directory = opendir(processDirectory);
    if (directory != 0) {
        CHBDirectoryEntry *entry = readdir(directory);
        while (entry != 0) {
            int processId = atoi(entry->m_name);
            if (processId > 0) {
                int threadId = 1;
                int clock;
                while ((clock = ClockId(processId, threadId)) != -1) {
                    CHBThreadLoad load;
                    load.m_clock = clock;
                    load.m_threadId = threadId++;
                    load.m_processId = processId;
                    load.m_load = 0.0f;
                    load.m_20 = 0;
                    m_loads.append(load);
                }
            }
            entry = readdir(directory);
        }
        hbSleep(m_delay);
        ClockTime(CLOCK_MONOTONIC, 0, &m_startTime);
        int index = m_loads.count();
        while (index-- > 0) {
            int current = index;
            CHBThreadLoad &load = m_loads.at(current);
            unsigned long long time = 0;
            if (ClockTime(load.m_clock, 0, &time) != -1)
                load.m_time = time;
        }
        closedir(directory);
    }
}

const char *CHBCpuLoad::findThreadName(int processId, int thread)
{
    const char *name = 0;
    int index = m_threads.count();
    while (index-- > 0) {
        if (thread == threadId(m_threads.at(index).m_threadId) && processId == m_threads.at(index).m_processId) {
            name = m_threads.at(index).m_name;
            index = -1;
        }
    }
    return name;
}

void CHBCpuLoad::addThreadNames(CHBThreadLoadResultList &results)
{
    int index = results.count();
    while (index-- > 0) {
        CHBThreadLoadResult &result = results.at(index);
        const char *name = findThreadName(result.m_processId, result.m_threadId);
        if (name != 0)
            result.m_threadName = name;
    }
}

void CHBCpuLoad::collect(CHBThreadLoadResultList &results, int count)
{
    int available = m_loads.count();
    qsort(&m_loads.at(0), available, sizeof(CHBThreadLoad), hbCompareLoad);
    results.clear();
    results.reserve(count);
    for (int i = 0; i < count; i++) {
        if (i < m_loads.count()) {
            CHBThreadLoadResult result;
            result.m_processId = m_loads.at(i).m_processId;
            result.m_threadId = m_loads.at(i).m_threadId;
            result.m_load = m_loads.at(i).m_load;
            result.m_threadName.format(threadNameFormat, result.m_threadId);
            results.append(result);
        }
    }
    addThreadNames(results);
}

CHBThreadLoadResult &CHBThreadLoadResult::operator=(const CHBThreadLoadResult &other)
{
    if (this != &other) {
        m_processId = other.m_processId;
        m_threadId = other.m_threadId;
        m_load = other.m_load;
        m_processName = other.m_processName;
        m_threadName = other.m_threadName;
        m_priority = other.m_priority;
    }
    return *this;
}
