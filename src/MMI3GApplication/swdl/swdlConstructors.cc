/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN18CGSwdlProgressBaseC1Esii=0x086edbe4 _ZTV18CGSwdlProgressBase=0x095cf7c0 _ZN16CSwdlProgressKeyC1Ehcti=0x086ddb28 _ZN16CSwdlProgressKeyD1Ev=0x086ddb7c _ZN11CSwdlTargetC2Ev=0x086df220 _ZN17CSwdlStoredTargetC1EPKv=0x086daca4 _ZTV17CSwdlStoredTarget=0x095cc558 _ZN11CTimerEventC2Ev=0x09088af4 _ZN13CTimerHandlerC2Ev=0x0808581c _ZN15CProcessMembersC1Ev=0x0861e648 _ZN12CProcessListC1Ev=0x0861e6cc _ZN23CSwdlProcessTimerEventsC1Ev=0x086ea830 _ZTV23CSwdlProcessTimerEvents=0x095cec5c _ZN12CTimerThreadC2Ev=0x08c781e8 _ZN16CSwdlTimerWorkerC1EPvPKv=0x086ed264 _ZTV16CSwdlTimerWorker=0x095cf3a0 _ZN14CSwdlTimerDataC1EPKv=0x086ed220 _ZN14CSwdlDeviceJobC1EPvRK9CHBString=0x086dbc90 _ZTV14CSwdlDeviceJob=0x095cc5e4 _ZN8CSwdlJobC2Ei=0x086ddecc _ZN10CSwdlQueueC1Ev=0x080642b0 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

extern const CHBTraceInfo s_progressTrace __asm__("d_09cf5944");
extern const CHBTraceInfo s_finishTrace __asm__("d_09cf592c");
extern const char s_noSteps[] __asm__("s_095cf7d0");
extern const char s_noParts[] __asm__("s_095cf7e4");
extern const char s_finish[] __asm__("s_095cf824");

class CSwdlProgressKey {
public:
    CSwdlProgressKey(unsigned char type, char device, unsigned short step, int part);
    ~CSwdlProgressKey();
    int m_0[2];
};

class CSwdlProgressReceiver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void report();
};

CSwdlProgressReceiver *receiverOf(const CSwdlProgressKey &key) __asm__("FUN_086eb8a4");

class CGSwdlProgressBase {
public:
    CGSwdlProgressBase(short type, int steps, int parts);
    virtual void report();
    void finish(int step, int part) __asm__("FUN_086edca8");

    int m_totalSteps;
    int m_step;
    char m_device;
    int m_10;
    int m_totalParts;
    short m_type;
};

CGSwdlProgressBase::CGSwdlProgressBase(short type, int steps, int parts)
    : m_totalSteps(steps), m_step(0), m_device(0), m_10(0), m_totalParts(parts), m_type(type)
{
    CHBTrace trace(&s_progressTrace);
    if (!m_totalSteps)
        trace.error(s_noSteps);
    if (!m_totalParts)
        trace.error(s_noParts);
}

void CGSwdlProgressBase::finish(int step, int part)
{
    CHBTrace trace(&s_finishTrace);
    trace.info(s_finish, step, part);
    m_step = m_totalSteps + 1;
    CSwdlProgressKey key(m_type, m_device, step, part);
    receiverOf(key)->report();
}

class CSwdlTarget {
public:
    CSwdlTarget();
    virtual void open();
    CASWDLString m_name;
    unsigned char m_kind;
    int m_unit;
    int m_size;
    int m_1c[12];
    int m_isValid;
};

class CSwdlStoredTarget : public CSwdlTarget {
public:
    CSwdlStoredTarget(const void *source);
    virtual void open();
    int load(const void *source) __asm__("FUN_086dabf0");
};

CSwdlStoredTarget::CSwdlStoredTarget(const void *source)
{
    if (load(source))
        m_isValid = 1;
}

int readText(const void *source, int limit, CASWDLString &text) __asm__("FUN_086e41f8");
int readByte(const void *source, unsigned char &value) __asm__("FUN_086e414c");
int readInt(const void *source, int &value) __asm__("FUN_086e41a4");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

int CSwdlStoredTarget::load(const void *source)
{
    CASWDLString name;
    unsigned char kind = 0;
    int unit = 0;
    int size = 0;
    if (readText(source, 255, name) && readByte(source, kind) && readInt(source, unit) && readInt(source, size)) {
        assignText(m_name, name);
        m_kind = kind;
        m_unit = unit;
        m_size = size;
        return 1;
    }
    return 0;
}

class CTimerEvent {
public:
    CTimerEvent();
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual void e4();
    virtual void e5();
    virtual void e6();
    virtual void e7();
    virtual void e8();
    virtual void e9();
    virtual void e10();
    virtual void e11();
};

class CTimerHandler {
public:
    CTimerHandler();
    virtual void timeout();
    int m_4[3];
};

class CProcessMembers {
public:
    CProcessMembers();
    int m_0[7];
};

class CProcessList {
public:
    CProcessList();
    int m_0[4];
};

class CSwdlProcessTimerEvents : public CTimerEvent, public CTimerHandler {
public:
    CSwdlProcessTimerEvents();
    virtual void e0();
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    CProcessMembers m_members;
    int m_40;
    CProcessList m_list;
};

CSwdlProcessTimerEvents::CSwdlProcessTimerEvents() : m_14(0), m_18(0), m_1c(0), m_20(0), m_40(0)
{
}

class CTimerThread {
public:
    CTimerThread();
    virtual void run();
    int m_4[10];
};

class CSwdlTimerData {
public:
    CSwdlTimerData(const void *source);
    int state() const { return m_state; }
    int m_0[3];
    int m_state;
};

class CSwdlTimerWorker : public CTimerThread {
public:
    CSwdlTimerWorker(void *owner, const void *source);
    virtual void run();
    int m_error;
    void *m_owner;
    CSwdlTimerData m_data;
};

CSwdlTimerWorker::CSwdlTimerWorker(void *owner, const void *source) : m_error(0), m_owner(owner), m_data(source)
{
    if (m_data.state() == 8)
        m_error = 9;
}

class CSwdlJob {
public:
    CSwdlJob(int kind);
    virtual void run();
    int m_4[7];
};

class CSwdlQueue {
public:
    CSwdlQueue();
    int m_0[4];
};

class CSwdlDeviceJob : public CSwdlJob {
public:
    CSwdlDeviceJob(void *owner, const CHBString &name);
    virtual void run();
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    short m_thread;
    CSwdlQueue m_queue;
    CHBString m_name;
    void *m_owner;
    CHBString m_text;
    int m_54;
    int m_58;
    int m_5c;
    int m_60;
    int m_64;
    int m_68;
    int m_6c;
    int m_70;
    int m_74;
    int m_78;
    int m_7c;
    int m_80;
    int m_84;
    int m_88;
};

CSwdlDeviceJob::CSwdlDeviceJob(void *owner, const CHBString &name)
    : CSwdlJob(1), m_20(0), m_28(0), m_2c(0), m_30(0), m_thread(32767), m_name(name), m_owner(owner), m_54(0), m_58(0),
      m_5c(0), m_60(0), m_64(0), m_68(0), m_6c(0), m_70(0), m_74(0), m_78(0), m_7c(0), m_80(0), m_84(0), m_88(0)
{
}
