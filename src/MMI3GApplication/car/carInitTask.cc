/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 atexit=0x0804bfac _ZN12CServiceListC1Ev=0x08073e7c _ZN12CServiceListD1Ev=0x0804d504 _ZGVZ12postInitTaskP10STaskOwnerE8services=0x09cff608 _ZZ12postInitTaskP10STaskOwnerE8services=0x09cff610 __tcf_0=0x0887d554 _ZN12CCarInitTaskC1EP10STaskOwner=0x0887a574 */
#include "CHBTrace.h"

void *operator new(unsigned int size) throw();

struct STaskQueue {
    int pad;
};

struct STaskOwner {
    char pad[0x570];
    STaskQueue queue;
};

class CServiceList {
public:
    CServiceList();
    ~CServiceList();
    int data[3];
};

class CCarInitTask {
public:
    CCarInitTask(STaskOwner *owner);
    char data[12];
};

extern const CHBTraceInfo traceInitTask __asm__("d_09cff48c");
extern const char sInitTask[] __asm__("s_09680e84");

void postTask(STaskQueue *queue, CCarInitTask *task) __asm__("FUN_08883278");
void postInitTask(STaskOwner *self) __asm__("FUN_0887bc0c");

void postInitTask(STaskOwner *self)
{
    CHBTrace trace(&traceInitTask);
    static CServiceList services;
    trace.info(sInitTask);
    postTask(&self->queue, new CCarInitTask(self));
}
