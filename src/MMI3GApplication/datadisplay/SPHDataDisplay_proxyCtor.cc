/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CDDProxyBaseP6C2EiiiPiS0_S0_=0x080936c8 _ZN20CSPHDataDisplayProxyC1Eii=0x0917252c _ZTV20CSPHDataDisplayProxy=0x099d57c8 _ZN16CDDAttributeListC1Ev=0x09170f58 _ZN15CDDVisibilitiesC1Ev=0x0917112c */
int *dataDisplayProxyInfo() __asm__("FUN_091724d4");

class CDDProxyBaseP6 {
public:
    CDDProxyBaseP6(int a, int b, int kind, int *info, int *attrs, int *flags);
    virtual ~CDDProxyBaseP6();
    char m_4[100];
};

class CDDAttributeList {
public:
    CDDAttributeList();
    char m_0[32];
};

class CDDVisibilities {
public:
    CDDVisibilities();
    int m_visibility;
    int m_command;
};

class CSPHDataDisplayProxy : public CDDProxyBaseP6 {
public:
    CSPHDataDisplayProxy(int a, int b);
    virtual void f();

    CDDAttributeList m_frames;
    char m_distanceBar;
    char m_89;
    CDDVisibilities m_stateLine;
    CDDVisibilities m_list;
    CDDVisibilities m_rgi;
    int m_attrs[7];
    int m_flags[2];
};

CSPHDataDisplayProxy::CSPHDataDisplayProxy(int a, int b)
    : CDDProxyBaseP6(a, b, 22, dataDisplayProxyInfo(), m_attrs, m_flags)
{
}
