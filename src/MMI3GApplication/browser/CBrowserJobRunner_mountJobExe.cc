/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZN16CBrowserMountJobC1Ei=0x0882457c */
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CHBTraceInfo traceMountJob __asm__("d_09cfc73c");
extern const char sMountJob[] __asm__("s_09657250");

struct CHBJobId {
    CHBJobId(const CHBJobId &id);
    int m_0[2];
};

class CBrowserMountJob {
public:
    CBrowserMountJob(int c);

    char m_0[48];
};

class CHBThread {
public:
    CHBJobId add(CBrowserMountJob *job) __asm__("FUN_08305dac");
};

class CBrowserJobRunner {
public:
    void mountJobExe(int c) __asm__("FUN_0881e7c4");

    char m_0[20];
    CHBThread *m_thread;
};

void CBrowserJobRunner::mountJobExe(int c)
{
    CHBTrace trace(&traceMountJob);
    if (trace.isEnabled(64))
        trace.debug(sMountJob, c);
    CBrowserMountJob *job = new CBrowserMountJob(c);
    m_thread->add(job);
}
