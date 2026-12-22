/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_registerTrace __asm__("d_09cf5f2c");
extern const CHBTraceInfo s_channelTrace __asm__("d_09cf5fe0");
extern char s_exceptionMutex[] __asm__("d_09cf5dfc");
extern const char s_alreadyRegistered[] __asm__("s_095d41d0");
extern const char s_entryAllocated[] __asm__("s_095d4204");
extern const char s_noQueueElement[] __asm__("s_095d4b00");
extern const char s_channelFile[] __asm__("s_095d490c");
void lockMutex(void *mutex) __asm__("FUN_0806b8b0");
void unlockMutex(void *mutex) __asm__("FUN_0806b908");
long long currentThread() __asm__("FUN_086fb5dc");
void raiseException(void *exception, int code) __asm__("FUN_086fb7b4");

struct CDSIExceptionEntry {
    int m_used;
    long long m_thread;
    int m_code;
    const char *m_name;
};

struct CDSIExceptionMap {
    void registerThread(const char *name) __asm__("FUN_086fb8f0");
    CDSIExceptionEntry m_entries[10];
};

void CDSIExceptionMap::registerThread(const char *name)
{
    CHBTrace trace(&s_registerTrace);
    lockMutex(s_exceptionMutex);
    long long thread = currentThread();
    for (int i = 0; i < 10; i++) {
        if (m_entries[i].m_used == 1 && m_entries[i].m_thread == thread) {
            trace.warning(s_alreadyRegistered, name);
            break;
        }
        if (!m_entries[i].m_used) {
            m_entries[i].m_used = 1;
            m_entries[i].m_code = -1;
            m_entries[i].m_thread = thread;
            m_entries[i].m_name = name;
            trace.info(s_entryAllocated, i, name);
            break;
        }
    }
    unlockMutex(s_exceptionMutex);
}

struct CDSIQueueElement {
    void init() __asm__("FUN_086fc3b4");
    int m_0[2];
};

struct CDSIElementList {
    void append(CDSIQueueElement *const &element) __asm__("FUN_0805f580");
    void add(CDSIQueueElement *element) { append(element); }
    int m_0[4];
};

struct CDSIThreadParameters {
    void *m_owner;
    int m_priority;
    int m_stackSize;
};

short createThread(const CDSIThreadParameters *parameters, int name) __asm__("FUN_086fc5d0");

struct CDSIMsgChannel {
    int start(int name) __asm__("FUN_086fcc40");
    int m_0[11];
    short m_thread;
    int m_30[7];
    CDSIElementList m_free;
};

int CDSIMsgChannel::start(int name)
{
    CHBTrace trace(&s_channelTrace);
    int i = 0;
    do {
        CDSIQueueElement *element = (CDSIQueueElement *)::operator new(8);
        if (!element) {
            trace.error(s_noQueueElement);
            return 0;
        }
        element->init();
        m_free.add(element);
        i++;
    } while (i < 20);
    CDSIThreadParameters parameters;
    parameters.m_priority = 2000;
    parameters.m_owner = this;
    parameters.m_stackSize = 4096;
    m_thread = createThread(&parameters, name);
    if (m_thread == 32767)
        hbAssertFailed(117, s_channelFile);
    return 1;
}
