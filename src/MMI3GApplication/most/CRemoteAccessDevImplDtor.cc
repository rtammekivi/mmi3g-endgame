/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV20CRemoteAccessDevImpl=0x095dde78 _ZN24CRemoteAccessDevImplBaseD2Ev=0x080753b4 _ZN26CRemoteAccessDevImplBase20D2Ev=0x08c55ed0 _ZN27CRemoteAccessDevImplBase128D2Ev=0x08182f1c _ZN27CRemoteAccessDevImplBase144D2Ev=0x080b43a4 _ZN18CRemoteAccessQueueD1Ev=0x0874386c _ZN20CRemoteAccessDevImplD0Ev=0x08742f00 _ZN20CRemoteAccessDevImplD1Ev=0x08743014 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

struct CHBTraceInfo;

class CHBTrace {
public:
    CHBTrace(const CHBTraceInfo *info);
    ~CHBTrace();
    void info(const char *format, ...) __asm__("FUN_08079ddc");

private:
    int m_0;
};

extern const CHBTraceInfo traceDestructor __asm__("d_09cf6c54");
extern const char s_095de800[] __asm__("d_095de800");

class CRemoteAccessDevImplRoot128;
class CRemoteAccessDevImplRoot144;

class CListenerRegistry {
public:
    void remove(CRemoteAccessDevImplRoot128 *listener) __asm__("FUN_0808fecc");
};

class CRemoteAccessService {
public:
    void remove(CRemoteAccessDevImplRoot144 *listener) __asm__("FUN_08c6e32c");
};

class CRemoteAccessSession {
public:
    CRemoteAccessService *service() __asm__("FUN_08754eb8");
    void remove(CRemoteAccessDevImplRoot144 *listener) __asm__("FUN_08c6f068");
};

class CRemoteAccessDevImplRoot0 {
public:
    virtual ~CRemoteAccessDevImplRoot0();
    virtual void r0_0();

private:
    int m_4[4];
};

class CRemoteAccessDevImplBase : public CRemoteAccessDevImplRoot0 {
public:
    CRemoteAccessDevImplBase();
    virtual ~CRemoteAccessDevImplBase();
};

class CRemoteAccessDevImplRoot20 {
public:
    virtual void r20_0();
    virtual void r20_1();
    virtual void r20_2();
    virtual void r20_3();
    virtual void r20_4();
    virtual void r20_5();

private:
    int m_4[26];
};

class CRemoteAccessDevImplBase20 : public CRemoteAccessDevImplRoot20 {
public:
    CRemoteAccessDevImplBase20();
    ~CRemoteAccessDevImplBase20();
};

class CRemoteAccessDevImplRoot128 {
public:
    virtual void r128_0();
    virtual void r128_1();
    virtual void r128_2();

private:
    int m_4[3];
};

class CRemoteAccessDevImplBase128 : public CRemoteAccessDevImplRoot128 {
public:
    CRemoteAccessDevImplBase128();
    ~CRemoteAccessDevImplBase128();
};

class CRemoteAccessDevImplRoot144 {
public:
    virtual void r144_0();
    virtual void r144_1();
    virtual void r144_2();
    virtual void r144_3();

private:
    int m_4[3];
};

class CRemoteAccessDevImplBase144 : public CRemoteAccessDevImplRoot144 {
public:
    CRemoteAccessDevImplBase144();
    ~CRemoteAccessDevImplBase144();
};

class CRemoteAccessQueue {
public:
    CRemoteAccessQueue();
    ~CRemoteAccessQueue();

private:
    int m_0[7];
};

class CRemoteAccessDevImpl : public CRemoteAccessDevImplBase, public CRemoteAccessDevImplBase20, public CRemoteAccessDevImplBase128, public CRemoteAccessDevImplBase144 {
public:
    CRemoteAccessDevImpl();
    virtual void c_0();
    virtual ~CRemoteAccessDevImpl();
    void operator delete(void *object) __asm__("FUN_0807e414");

private:
    CListenerRegistry *m_160;
    CRemoteAccessQueue m_164;
    CRemoteAccessSession *m_192;
};

CRemoteAccessDevImpl::~CRemoteAccessDevImpl()
{
    CHBTrace trace(&traceDestructor);
    trace.info(s_095de800);
    CRemoteAccessDevImpl *listener = this;
    m_160->remove(listener);
    m_192->service()->remove(this);
    m_192->remove(this);
}
