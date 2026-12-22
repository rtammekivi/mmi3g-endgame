/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV20CRemoteAccessDevImpl=0x095dde78 _ZN20CRemoteAccessDevImplC1Ev=0x087430f8 _ZN13CMostDevImplAC2Ev=0x08075388 _ZN13CMostDevImplBC2Ev=0x08c55ea4 _ZN13CMostDevImplCC2Ev=0x08182f60 _ZN13CMostDevImplDC2Ev=0x080b44a4 _ZN12CPDebugShellC1Ev=0x08743680 */
#include "CHBTrace.h"

extern const CHBTraceInfo constructorInfo __asm__("d_09cf6c60");
extern const char constructorText[] __asm__("d_095de824");

class CMostDevImplA {
public:
    CMostDevImplA();
    virtual ~CMostDevImplA();
    virtual void onEvent();

private:
    int m_4[4];
};

class CMostDevImplB {
public:
    CMostDevImplB();
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();

private:
    int m_4[26];
};

class CMostDevImplC {
public:
    CMostDevImplC();
    virtual void c0();
    virtual void c1();
    virtual void c2();

private:
    int m_4[3];
};

class CMostDevImplD {
public:
    CMostDevImplD();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();

private:
    int m_4[3];
};

class CMostProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void cancel();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int notify();
    int process() __asm__("FUN_08099b1a");

private:
    char m_4[80];
    int m_84;
};

class CVersionProperty : public CMostProperty {
public:
    int setMajor(int major) __asm__("FUN_0875add4");
    int setMinor(int minor) __asm__("FUN_0875ae2c");
    int setRevision(int revision) __asm__("FUN_0875ae84");
};

class CGetVersionProperty : public CMostProperty {
public:
    int setMajor(int major) __asm__("FUN_0875b0c8");
    int setMinor(int minor) __asm__("FUN_0875b120");
    int setRevision(int revision) __asm__("FUN_0875b178");
};

class CErrorProperty : public CMostProperty {
public:
    int setCode(int code) __asm__("FUN_087590f4");
    int setInfo(int info) __asm__("FUN_0875914c");
    int setFlags(int flags) __asm__("FUN_087591a4");
};

class CRemoteService {
public:
    void addListener(CMostDevImplD *listener) __asm__("FUN_08c6dc20");
};

class CRemoteSession {
public:
    CRemoteService *service() __asm__("FUN_08754eb8");
};

struct CRemoteAccessProperties {
    char m_0[184];
    CErrorProperty m_184;
    char m_272[5820];
    CVersionProperty m_6092;
    char m_6180[316];
    CGetVersionProperty m_6496;
};

CRemoteAccessProperties *createProperties(int function, CMostDevImplC *client, int options) __asm__("FUN_08742dd8");
CRemoteSession *createSession(int function, CMostDevImplD *client, int options) __asm__("FUN_084dff14");
void registerListener(CMostDevImplC *listener) __asm__("FUN_08182b80");

class CPDebugShell {
public:
    CPDebugShell();

private:
    int m_0[6];
};

class CRemoteAccessDevImpl : public CMostDevImplA, public CMostDevImplB, public CMostDevImplC, public CMostDevImplD {
public:
    CRemoteAccessDevImpl();
    virtual void activate();
    virtual ~CRemoteAccessDevImpl();

private:
    CRemoteAccessProperties *m_160;
    CPDebugShell m_164;
    int m_188;
    CRemoteSession *m_192;
};

CRemoteAccessDevImpl::CRemoteAccessDevImpl()
    : m_160(createProperties(10, this, 0)), m_188(0), m_192(createSession(1, this, 0))
{
    CHBTrace trace(&constructorInfo);
    trace.info(constructorText);
    registerListener(this);
    CVersionProperty &version = m_160->m_6092;
    version.setMajor(1);
    version.setMinor(1);
    version.setRevision(0);
    version.notify();
    version.process();
    CGetVersionProperty &getVersion = m_160->m_6496;
    getVersion.setMajor(1);
    getVersion.setMinor(1);
    getVersion.setRevision(0);
    getVersion.notify();
    getVersion.process();
    CErrorProperty &error = m_160->m_184;
    error.setCode(0);
    error.setInfo(0);
    error.setFlags(0);
    error.notify();
    error.process();
    m_192->service()->addListener(this);
}
