/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct CNvTransportParser {
    virtual void v0();
    virtual ~CNvTransportParser();
    virtual int Restart();
    virtual int Start();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int Init();
    virtual int Release();
    virtual void v12();
    void ResetPids();
    char pad4[32];
    long long t36;
    int x44;
    int pad48;
    long long t52;
    long long t60;
    long long t68;
    int x76;
    int pad80;
    int refs;
    char pad88[0xbc - 88];
    int pids[8];
    int padde;
    int pid_e0;
    int pade4;
    int x_e8;
};

void CNvTransportParser::ResetPids()
{
    pids[0] = 0xff;
    pids[1] = 0xff;
    pids[2] = 0xff;
    pids[3] = 0xff;
    pids[4] = 0xff;
    pids[5] = 0xff;
    pids[6] = 0xff;
    pids[7] = 0xff;
}

int CNvTransportParser::Init()
{
    x76 = 1;
    t36 = 0;
    t52 = 0;
    t60 = 0;
    x44 = 0;
    t68 = 0;
    return 0;
}

int CNvTransportParser::Release()
{
    if (--refs == 0) {
        delete this;
        return 0;
    }
    return refs;
}

int CNvTransportParser::Restart()
{
    pid_e0 = -1;
    x_e8 = 0;
    return Start();
}

__asm__(".global FUN_081a8400\n.set FUN_081a8400, _ZN18CNvTransportParser9ResetPidsEv\n"
        ".global s_081a8420\n.set s_081a8420, _ZN18CNvTransportParser4InitEv\n"
        ".global FUN_081a8460\n.set FUN_081a8460, _ZN18CNvTransportParser7ReleaseEv");
