/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#pragma interface

extern const char s_threadName[] __asm__("s_095caef8");

class CSwdlJobBase {
public:
    virtual ~CSwdlJobBase();
    virtual void run();
    virtual int isThreaded();
};

class CSwdlJob : public CSwdlJobBase {
};

short startThread(const int &priority, CSwdlJobBase *const &job, const char *name) __asm__("FUN_086b03fc");

struct CSwdlIocTarget {
    void runJob(CSwdlJob *job) __asm__("FUN_086d556c");
    int m_0[133];
    short m_thread;
};

void CSwdlIocTarget::runJob(CSwdlJob *job)
{
    if (job->isThreaded())
        m_thread = startThread(1, job, s_threadName);
    else
        job->run();
}
