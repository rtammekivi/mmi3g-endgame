/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c _ZdlPv=0x08054dcc _ZN19CHBService_0804d9b4C2Ev=0x0804d9b4 _ZN19CHBService_0804d9b4D2Ev=0x0804d9e0 _ZN29CSPLoaderControlStub_08062980C2Ev=0x08062980 _ZN29CSPLoaderControlStub_08062980D2Ev=0x080629c0 _ZTV20CSPLoaderControlImpl=0x08078acc _ZN20CSPLoaderControlImplC1Ev=0x080620fc _ZN20CSPLoaderControlImplD0Ev=0x08061bcc _ZN20CSPLoaderControlImplD1Ev=0x08061e14 _ZThn920_N20CSPLoaderControlImplD0Ev=0x08061b30 _ZThn920_N20CSPLoaderControlImplD1Ev=0x08061d78 _ZThn904_N20CSPLoaderControlImplD0Ev=0x08061b40 _ZThn904_N20CSPLoaderControlImplD1Ev=0x08061d88 _ZThn888_N20CSPLoaderControlImplD0Ev=0x08061b50 _ZThn888_N20CSPLoaderControlImplD1Ev=0x08061d98 _ZThn872_N20CSPLoaderControlImplD0Ev=0x08061b60 _ZThn872_N20CSPLoaderControlImplD1Ev=0x08061da8 _ZThn856_N20CSPLoaderControlImplD0Ev=0x08061b70 _ZThn856_N20CSPLoaderControlImplD1Ev=0x08061db8 _ZThn840_N20CSPLoaderControlImplD0Ev=0x08061b80 _ZThn840_N20CSPLoaderControlImplD1Ev=0x08061dc8 _ZThn824_N20CSPLoaderControlImplD0Ev=0x08061b90 _ZThn824_N20CSPLoaderControlImplD1Ev=0x08061dd8 _ZThn808_N20CSPLoaderControlImplD0Ev=0x08061ba0 _ZThn808_N20CSPLoaderControlImplD1Ev=0x08061de8 _ZThn792_N20CSPLoaderControlImplD0Ev=0x08061bb0 _ZThn792_N20CSPLoaderControlImplD1Ev=0x08061df8 _ZThn20_N20CSPLoaderControlImplD0Ev=0x08061bc0 _ZThn20_N20CSPLoaderControlImplD1Ev=0x08061e08 _ZN9V08078c38C2Ev=0x08061fb8 _ZN9V08078c38D2Ev=0x08061a10 _ZN9V08078c4cC2Ev=0x08061fdc _ZN9V08078c4cD2Ev=0x08061a30 _ZN9V08078c60C2Ev=0x08062000 _ZN9V08078c60D2Ev=0x08061a50 _ZN9V08078c74C2Ev=0x08062024 _ZN9V08078c74D2Ev=0x08061a70 _ZN9V08078c88C2Ev=0x08062048 _ZN9V08078c88D2Ev=0x08061a90 _ZN9V08078c9cC2Ev=0x0806206c _ZN9V08078c9cD2Ev=0x08061ab0 _ZN9V08078cb0C2Ev=0x08062090 _ZN9V08078cb0D2Ev=0x08061ad0 _ZN9V08078cc4C2Ev=0x080620b4 _ZN9V08078cc4D2Ev=0x08061af0 _ZN9V08078cd8C2Ev=0x080620d8 _ZN9V08078cd8D2Ev=0x08061b10 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceLoaderControlDtor __asm__("d_08080904");
extern const CHBTraceInfo traceLoaderControlStart __asm__("d_08080910");
unsigned short startPollingThread(int context, const char *name) __asm__("FUN_08062524");
int hbThreadJoin(unsigned short id) __asm__("FUN_08059ea8");

class CPMldrWrapper {
public:
    static CPMldrWrapper *instance() __asm__("FUN_08060c70");
};

struct LoaderInfoInit {
    void init() __asm__("FUN_0806cd9c");
};

struct DriveInfoInit {
    void init() __asm__("FUN_0806cdf4");
};

class CHBService_0804d9b4 {
public:
    CHBService_0804d9b4();
    virtual ~CHBService_0804d9b4();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();

private:
    int m_4[4];
};

class CSPLoaderControlStub_08062980 {
public:
    CSPLoaderControlStub_08062980();
    virtual ~CSPLoaderControlStub_08062980();
    virtual void sf2();
    virtual void sf3();
    virtual void sf4();
    virtual void sf5();
    virtual void sf6();
    virtual void sf7();
    virtual void sf8();
    virtual void sf9();
    virtual void sf10();
    virtual void sf11();
    virtual void sf12();
    virtual void sf13();
    virtual void sf14();
    virtual void sf15();
    virtual void sf16();
    virtual void sf17();
    virtual void sf18();

    void reset()
    {
        m_info.init();
        m_drive.init();
        m_connection = 2;
    }

    char m_4[104];
    LoaderInfoInit m_info;
    char m_109[267];
    DriveInfoInit m_drive;
    char m_377[379];
    int m_connection;
    int m_2f8[3];
};

class V08078c38 {
public:
    V08078c38();
    virtual ~V08078c38();
    virtual void f();
    void connect() __asm__("FUN_08060cb4");

private:
    int m_4[3];
};

class V08078c4c {
public:
    V08078c4c();
    virtual ~V08078c4c();
    virtual void f();
    void connect() __asm__("FUN_08060cd0");

private:
    int m_4[3];
};

class V08078c60 {
public:
    V08078c60();
    virtual ~V08078c60();
    virtual void f();
    void connect() __asm__("FUN_08060cec");

private:
    int m_4[3];
};

class V08078c74 {
public:
    V08078c74();
    virtual ~V08078c74();
    virtual void f();
    void connect() __asm__("FUN_08060d08");

private:
    int m_4[3];
};

class V08078c88 {
public:
    V08078c88();
    virtual ~V08078c88();
    virtual void f();
    void connect() __asm__("FUN_08060d5c");

private:
    int m_4[3];
};

class V08078c9c {
public:
    V08078c9c();
    virtual ~V08078c9c();
    virtual void f();
    void connect() __asm__("FUN_08060d24");

private:
    int m_4[3];
};

class V08078cb0 {
public:
    V08078cb0();
    virtual ~V08078cb0();
    virtual void f();
    void connect() __asm__("FUN_08060d40");

private:
    int m_4[3];
};

class V08078cc4 {
public:
    V08078cc4();
    virtual ~V08078cc4();
    virtual void f();
    void connect() __asm__("FUN_08060d78");

private:
    int m_4[3];
};

class V08078cd8 {
public:
    V08078cd8();
    virtual ~V08078cd8();
    virtual void f();
    void connect() __asm__("FUN_08060d94");

private:
    int m_4[3];
};

class CSPLoaderControlImpl : public CHBService_0804d9b4, public CSPLoaderControlStub_08062980, public V08078c38, public V08078c4c, public V08078c60, public V08078c74, public V08078c88, public V08078c9c, public V08078cb0, public V08078cc4, public V08078cd8 {
public:
    virtual void vf2();
    CSPLoaderControlImpl();
    virtual ~CSPLoaderControlImpl();
    void start(int context) __asm__("FUN_08062558");

private:
    unsigned short m_threadId;
    CPMldrWrapper *m_wrapper;
};

CSPLoaderControlImpl::CSPLoaderControlImpl() : m_threadId(0x7fff), m_wrapper(CPMldrWrapper::instance())
{
    reset();
}

CSPLoaderControlImpl::~CSPLoaderControlImpl()
{
    CHBTrace trace(&traceLoaderControlDtor);
    trace.info("Destructor of CSPLoaderControlImpl called");
    if (m_threadId != 0x7fff) {
        if (hbThreadJoin(m_threadId))
            m_threadId = 0x7fff;
        else
            trace.warning("Error joining mPollingThreadID!");
    }
}

void CSPLoaderControlImpl::start(int context)
{
    CHBTrace trace(&traceLoaderControlStart);
    V08078c38::connect();
    V08078c4c::connect();
    V08078c60::connect();
    V08078c74::connect();
    V08078c9c::connect();
    V08078cb0::connect();
    V08078c88::connect();
    V08078cc4::connect();
    V08078cd8::connect();
    m_threadId = startPollingThread(context, "PollingThread");
    if (m_threadId == 0x7fff)
        trace.error("Error starting the polling thread!");
}
