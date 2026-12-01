/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -nopad */
/* asmtree-syms: _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__(".set _ZTV12CNvSpyServer, d_082b5a4e + 2");
__asm__(".set _ZTV12INvSpyServer, 0x082b5ef4");
__asm__(".set _ZN9CNvTargetC1Ev, FUN_08168de0");
__asm__(".global FUN_0816c5a0\n.set FUN_0816c5a0, _ZN12CNvSpyServerC1Ev");
__asm__(".global FUN_0816c680\n.set FUN_0816c680, _ZN12CNvSpyServerD1Ev");
__asm__(".global FUN_0816c740\n.set FUN_0816c740, _ZN12CNvSpyServerD0Ev");
__asm__(".global FUN_0816c800\n.set FUN_0816c800, _ZN12CNvSpyServer5StartEv");

struct INvTarget {
    virtual int v0();
    virtual void Release();
};

struct CNvTarget : INvTarget {
    CNvTarget();
    char d[0xd0];
};

struct INvSpyServer {
    virtual int Start() = 0;
    virtual int s1() = 0;
    virtual int s2() = 0;
    virtual int s3() = 0;
    virtual int s4() = 0;
    virtual int s5() = 0;
    virtual int s6() = 0;
    virtual int s7() = 0;
    virtual int s8() = 0;
    virtual int s9() = 0;
    virtual int s10() = 0;
    virtual int s11() = 0;
    virtual int s12() = 0;
    virtual int s13() = 0;
    virtual ~INvSpyServer() {}
};

struct CNvSpyServer : INvSpyServer {
    CNvSpyServer();
    ~CNvSpyServer();
    int Start();
    int s1();
    int s2();
    int s3();
    int s4();
    int s5();
    int s6();
    int s7();
    int s8();
    int s9();
    int s10();
    int s11();
    int s12();
    int s13();
    INvTarget *target;
};

CNvSpyServer::CNvSpyServer() : target(0)
{
}

CNvSpyServer::~CNvSpyServer()
{
    if (target)
        target->Release();
}

int CNvSpyServer::Start()
{
    if (!target)
        target = new CNvTarget;
    return 0;
}
