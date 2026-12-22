/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CHBThreadListC1Ev=0x08082190 _ZN13CHBThreadListD1Ev=0x08082274 _ZN13CHBThreadInfoC1ERK16CHBThreadRawInfo=0x080823a8 */
#include "CHBTrace.h"

extern "C" void *memset(void *to, int value, unsigned size);

enum { THREAD_CURRENT = 0xffff, THREAD_NONE = 0x7fff };

struct CHBThreadRawInfo {
    unsigned short m_id;
    int m_state;
    int m_8;
    int m_12;
    unsigned long long m_runningTime;
    int m_24;
    char m_name[68];
};

class CHBThreadInfo {
public:
    CHBThreadInfo(const CHBThreadRawInfo &raw);
    CHBThreadInfo(const CHBThreadInfo &other);
};

class CHBThreadList {
public:
    CHBThreadList();
    CHBThreadList(const CHBThreadList &other);
    ~CHBThreadList();

private:
    int m_0[24];
};

class CHBThreadProvider {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vf12();
    virtual void vf16();
    virtual void query(int threadId, CHBThreadRawInfo *info);
};

struct CHBThreadEntry {
    const char *m_name;
    int m_4;
    int m_component;
};

struct CHBThreadRegistry {
    int m_0[6];
    const char **m_components;
    unsigned m_count;
    CHBThreadEntry *m_threads;
};

int hbThreadId() __asm__("FUN_08083014");
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08082e60");
void hbLogSystemError(int code, int level, int error, const char *text) __asm__("FUN_0807fb38");
void hbExit(int status) __asm__("FUN_0806b224");
void hbTerminate() __asm__("FUN_08083d90") __attribute__((noreturn));
void hbReadThreads(CHBThreadList &list) __asm__("FUN_0806a0a0");
CHBThreadRegistry *hbThreadRegistry() __asm__("FUN_0806a110");

int reportHeap(int) __asm__("FUN_0806a49c");
int reportThreads(int) __asm__("FUN_0806a704");
int reportMemory(int) __asm__("FUN_0806a820");
void reportLoad(int) __asm__("FUN_0806a9ec");

extern CHBThreadProvider *threadProvider __asm__("d_09a31264");
extern void *volatile statusReporter __asm__("d_09a31268");
extern CHBTraceInfo systemErrorTrace __asm__("d_09a6b16c");
extern const char errorFormat[] __asm__("s_093d441c");
extern const char unknownComponent[] __asm__("d_093d4434");

void hbAbortProcess() __asm__("FUN_08069310");
void reportStatus() __asm__("FUN_0806ac8c");
int hbSystemError(const char *text, bool quiet, int error) __asm__("FUN_0806b1a4");
CHBThreadList hbThreadList() __asm__("FUN_0806b250");
CHBThreadInfo hbThreadInfo(int threadId) __asm__("FUN_0806b27c");
void hbQueryThread(int threadId, CHBThreadRawInfo *info) __asm__("FUN_0806a0c4");
const char *hbComponentName(unsigned threadId) __asm__("FUN_0806b2c4");
const char *hbThreadName(unsigned threadId, const char *fallback) __asm__("FUN_0806b324");

void hbAbortProcess()
{
    hbExit(1);
    hbTerminate();
}

void hbQueryThread(int threadId, CHBThreadRawInfo *info)
{
    if (threadProvider) {
        info->m_state = -2;
        info->m_id = THREAD_NONE;
        info->m_8 = 0;
        info->m_12 = -1;
        info->m_runningTime = 0;
        info->m_24 = 0;
        info->m_name[0] = 0;
        threadProvider->query(threadId, info);
    }
}

void reportStatus()
{
    if (statusReporter) {
        reportHeap(0);
        reportThreads(0);
        reportMemory(0);
        reportLoad(0);
    }
}

int hbSystemError(const char *text, bool quiet, int error)
{
    if (!quiet) {
        CHBTrace trace(&systemErrorTrace);
        if (error == 0) {
            trace.error(text);
            hbErrorLog(0, 1, text);
        } else {
            trace.error(errorFormat, text, error);
            hbLogSystemError(0, 1, error, text);
        }
    }
    return -1;
}

CHBThreadList hbThreadList()
{
    CHBThreadList list;
    hbReadThreads(list);
    return list;
}

CHBThreadInfo hbThreadInfo(int threadId)
{
    CHBThreadRawInfo raw;
    memset(&raw, 0, sizeof(raw));
    hbQueryThread(threadId, &raw);
    return CHBThreadInfo(raw);
}

const char *hbComponentName(unsigned threadId)
{
    CHBThreadRegistry *registry = hbThreadRegistry();
    if (threadId == THREAD_CURRENT)
        threadId = hbThreadId();
    if (registry && threadId < registry->m_count) {
        const char *name = registry->m_components[registry->m_threads[threadId].m_component];
        if (name)
            return name;
    }
    return unknownComponent;
}

const char *hbThreadName(unsigned threadId, const char *fallback)
{
    CHBThreadRegistry *registry = hbThreadRegistry();
    if (threadId == THREAD_CURRENT)
        threadId = hbThreadId();
    const char *name = 0;
    if (registry && threadId < registry->m_count)
        name = registry->m_threads[threadId].m_name;
    if (name == 0)
        name = fallback;
    return name;
}
