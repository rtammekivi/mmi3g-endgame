/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
#include "CHBTrace.h"

enum { THREAD_CURRENT = 0xffff, THREAD_NONE = 0x7fff };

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

int hbThreadId() __asm__("FUN_08059818");
void hbErrorLog(int code, int level, const char *format, ...) __asm__("FUN_08059664");
void hbLogSystemError(int code, int level, int error, const char *text) __asm__("FUN_080564c0");
CHBThreadRegistry *hbThreadRegistry() __asm__("FUN_08045708");
extern CHBTraceInfo systemErrorTrace __asm__("d_080802f8");
extern const char errorFormat[] __asm__("s_08075d64");
extern const char unknownComponent[] __asm__("d_08075d7c");
int hbSystemError(const char *text, bool quiet, int error) __asm__("FUN_080467e0");
const char *hbComponentName(unsigned threadId) __asm__("FUN_08046900");
const char *hbThreadName(unsigned threadId, const char *fallback) __asm__("FUN_08046960");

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
