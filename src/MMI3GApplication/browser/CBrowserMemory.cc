/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c close=0x0804d12c free=0x0805e7a0 fstat64=0x0804a374 malloc=0x0805e5e0 open64=0x0804b9a8 */
#include "CHBEZWorkerThread.h"

extern const char s_noHandling[] __asm__("s_094ec550");
extern const char s_sizeMismatch[] __asm__("s_094ec594");
extern const char s_alreadyAllocated[] __asm__("s_094ec5e0");
extern const char s_proc[] __asm__("s_094ec624");
extern const char s_openFailed[] __asm__("s_094ec62c");
extern const char s_statFailed[] __asm__("s_094ec65c");
extern const char s_outOfMemory[] __asm__("s_094ec68c");
extern const char s_lowMemory[] __asm__("s_094ec6fc");
extern const char s_allocating[] __asm__("s_094ec770");
extern const char s_allocated[] __asm__("s_094ec7b0");
extern const char s_mallocFailed[] __asm__("s_094ec7d4");
extern const char s_freeNoHandling[] __asm__("s_094ec7f8");
extern const char s_freeWrongPointer[] __asm__("s_094ec838");
extern const char s_freeNotAllocated[] __asm__("s_094ec87c");
extern const char s_wrongConfiguration[] __asm__("s_094ec8bc");
extern const char s_handlingChanged[] __asm__("s_094ec90c");
extern const char s_configuration[] __asm__("s_094ec964");

struct stat {
    long long st_ino;
    long long st_size;
    int m_16[14];
};

extern "C" {
int open64(const char *path, int flags, ...);
int fstat64(int file, struct stat *status);
int close(int file);
void *malloc(unsigned size);
void free(void *address);
}

void *CBrowserMemory::allocate(int size)
{
    CHBTrace trace(&traceMemory);
    if (m_handling == None) {
        trace.error(s_noHandling);
        return 0;
    }
    if (size != m_size)
        trace.info(s_sizeMismatch, size, m_size);
    if (m_allocated)
        trace.error(s_alreadyAllocated);
    else {
        if (m_address == 0) {
            int file = open64(s_proc, 0);
            if (file == -1)
                trace.warning(s_openFailed, s_proc);
            else {
                struct stat status;
                if (fstat64(file, &status) == -1)
                    trace.warning(s_statFailed, s_proc);
                else if (status.st_size - m_size < 5 * 1024 * 1024)
                    trace.error(s_outOfMemory, size, (int)(status.st_size - m_size));
                else if (status.st_size - size < 10 * 1024 * 1024)
                    trace.warning(s_lowMemory, size, (int)(status.st_size - m_size));
                else
                    trace.info(s_allocating, m_size, (int)(status.st_size - size));
                close(file);
            }
            m_address = malloc(m_size);
            trace.info(s_allocated, m_size, m_address);
            if (m_address == 0)
                trace.error(s_mallocFailed);
        }
        m_allocated = 1;
    }
    return m_address;
}

void CBrowserMemory::release(void *address)
{
    CHBTrace trace(&traceMemory);
    if (m_handling == None) {
        trace.warning(s_freeNoHandling);
        return;
    }
    if (address != m_address) {
        trace.warning(s_freeWrongPointer, address, m_address);
        return;
    }
    if (!m_allocated)
        trace.warning(s_freeNotAllocated);
    else {
        if (m_handling == Release && m_size) {
            if (address) {
                free(address);
                m_address = 0;
            }
        }
        m_allocated = 0;
    }
}

static inline int isWrong(int size, int handling)
{
    return handling == 0 || size < 0;
}

int CBrowserMemory::configure(int size, int handling)
{
    CHBTrace trace(&traceMemory);
    if (isWrong(size, handling)) {
        trace.warning(s_wrongConfiguration, size, handling);
        return m_size;
    }
    int same = m_handling == handling;
    if (!same && m_handling == None) {
        m_handling = handling;
        m_size = size;
    } else if (same) {
        switch (m_handling) {
        case None:
            m_handling = handling;
            m_size = size;
            break;
        case Release:
            if (!m_address)
                m_size = size;
            break;
        }
    } else
        trace.warning(s_handlingChanged, m_handling, handling);
    if (m_size < 4096)
        m_size <<= 20;
    trace.info(s_configuration, size, handling, getSize());
    return getSize();
}
