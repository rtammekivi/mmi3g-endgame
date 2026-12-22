/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-gcse -fno-cse-follow-jumps -fno-cse-skip-blocks */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CSwdlIocTargetD0Ev=0x086d52a0 _ZN14CSwdlIocTargetD1Ev=0x086d5454 _ZTV14CSwdlIocTarget=0x095cab0c _ZN16CSwdlMostControlD2Ev=0x086aa278 _ZN15CSwdlMostClientD2Ev=0x086aa298 _ZN23CSPSwdlDevCtrlClientJobD2Ev=0x086c0778 _ZN15CSwdlTargetBaseD2Ev=0x086b26f4 _ZN18CSwdlDeviceVersionD1Ev=0x086e5bfc */
#include "CSwdlTargetBases.h"
#include "CSwdlMostClients.h"
#include "CSPSwdlDevCtrlClientJob.h"

#pragma interface

class CSwdlIocListener {
public:
    virtual void ioc0();
    virtual void ioc1();
    virtual void ioc2();
    virtual void ioc3();
    int m_4[2];
};

class CSwdlIocTarget : public CSwdlTargetBase,
                       public CSwdlMostControl,
                       public CSPSwdlDevCtrlClientJob,
                       public CSwdlIocListener,
                       public CSwdlMostClient {
public:
    CSwdlIocTarget(const CHBString &name);
    virtual ~CSwdlIocTarget();
    virtual void activate();
    virtual void deactivate();

    int m_154;
    CSwdlDeviceVersion m_version;
    int m_1f8[4];
    CHBString m_name;
    CSwdlWorker *m_reader;
    CSwdlWorker *m_writer;
};

CSwdlIocTarget::~CSwdlIocTarget()
{
    if (m_reader) {
        m_reader->release();
        m_reader = 0;
    }
    if (m_writer) {
        m_writer->release();
        m_writer = 0;
    }
}
