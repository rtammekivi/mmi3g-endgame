/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CBrowserPresCtrlStubC2Ev=0x0913d300 _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN15CBrowserDevCtrlC2EPKc=0x08f67c70 _ZN19CBrowserDevListenerC2Ev=0x08f6313c _ZN26CDisplayManagementPresCtrlC2EPKc=0x09179cb4 _ZN26CSoftwareDownloadSelectionC2EPKc=0x08607ddc _ZN7CHddMgrC2EPKc=0x09032aec _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN21CBrowserStateListenerC2Ev=0x0881a3f8 _ZN20CBrowserStateMachineC1EP21CBrowserStateListener=0x0881aa1c _ZN16CBrowserMediaMgrC1EP21CBrowserMediaListener=0x08822f6c _ZN18CBrowserActivationC1Ev=0x0881f21c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN16CBrowserPresCtrlC1Ev=0x08818ae0 _ZTV16CBrowserPresCtrl=0x09651e1c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo browserCtorTrace __asm__("d_09cfc710");
extern const char nameBrowserDevCtrl[] __asm__("s_09654818");
extern const char nameDisplayManagement[] __asm__("s_09654828");
extern const char nameDownloadSelection[] __asm__("s_09654844");
extern const char nameHddMgr[] __asm__("s_09654860");
extern const char emptyText[] __asm__("s_096527bc");
extern const char msgStartStopFix[] __asm__("s_0965486c");
extern const char msgInstanceName[] __asm__("s_09652f04");
extern const char *startUrl __asm__("d_09a3ba84");
extern const CHBString downloadInstance __asm__("d_09cfc264");
struct SDownloadClient;
extern const SDownloadClient downloadClient __asm__("d_09cfc268");

class CBrowserPresCtrlStub {
public:
    CBrowserPresCtrlStub();
    virtual ~CBrowserPresCtrlStub();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();

private:
    int m_4[31];

protected:
    int m_availableMedia[14];
};

class CHBDeviceBase {
public:
    CHBDeviceBase();
    virtual ~CHBDeviceBase();

private:
    int m_4[4];
};

class CProxyListener {
public:
    virtual ~CProxyListener();
    virtual void p2();
    virtual void p3();

private:
    int m_4[2];
};

class CBrowserDevCtrlBase {
public:
    virtual ~CBrowserDevCtrlBase();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();

private:
    int m_4[3];
};

class CBrowserDevCtrl : public CBrowserDevCtrlBase, public CProxyListener {
public:
    CBrowserDevCtrl(const char *name);
    virtual ~CBrowserDevCtrl();
};

class CBrowserDevListener {
public:
    CBrowserDevListener();
    virtual ~CBrowserDevListener();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
    virtual void l30();
    virtual void l31();
    virtual void l32();
    virtual void l33();
    virtual void l34();
    virtual void l35();
    virtual void l36();
    virtual void l37();
    virtual void l38();
    virtual void l39();
    virtual void l40();
    virtual void l41();

private:
    int m_4[26];
};

class CDisplayManagementPresCtrlBase {
public:
    virtual ~CDisplayManagementPresCtrlBase();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();

private:
    int m_4[3];
};

class CDisplayManagementPresCtrl : public CDisplayManagementPresCtrlBase, public CProxyListener {
public:
    CDisplayManagementPresCtrl(const char *name);
    virtual ~CDisplayManagementPresCtrl();
};

class CSoftwareDownloadSelectionBase {
public:
    virtual ~CSoftwareDownloadSelectionBase();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void w6();
    virtual void w7();
    virtual void w8();
    virtual void w9();
    virtual void w10();
    virtual void w11();
    virtual void w12();
    virtual void w13();
    virtual void w14();

private:
    int m_4[3];
};

class CSoftwareDownloadSelection : public CSoftwareDownloadSelectionBase, public CProxyListener {
public:
    CSoftwareDownloadSelection(const char *name);
    virtual ~CSoftwareDownloadSelection();
    void activate(const SDownloadClient &client, int active, int a, int b) __asm__("FUN_08588ed8");
};

class CHddMgrBase {
public:
    virtual ~CHddMgrBase();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual void h23();
    virtual void h24();
    virtual void h25();
    virtual void h26();
    virtual void h27();
    virtual void h28();
    virtual void h29();
    virtual void h30();
    virtual void h31();
    virtual void h32();
    virtual void h33();
    virtual void h34();
    virtual void h35();
    virtual void h36();
    virtual void h37();
    virtual void h38();
    virtual void h39();
    virtual void h40();
    virtual void h41();
    virtual void h42();
    virtual void h43();
    virtual void h44();
    virtual void h45();
    virtual void h46();
    virtual void h47();
    virtual void h48();
    virtual void h49();
    virtual void h50();
    virtual void h51();

private:
    int m_4[3];
};

class CHddMgr : public CHddMgrBase, public CProxyListener {
public:
    CHddMgr(const char *name);
    virtual ~CHddMgr();
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void t2();

private:
    int m_4[3];
};

class CBrowserStateListener {
public:
    CBrowserStateListener();
    virtual ~CBrowserStateListener();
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
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26();
    virtual void e27();
    virtual void e28();
    virtual void e29();
    virtual void e30();
    virtual void e31();
    virtual void e32();
    virtual void e33();
    virtual void e34();
    virtual void e35();
    virtual void e36();
    virtual void e37();
    virtual void e38();
    virtual void e39();
    virtual void e40();
    virtual void e41();
    virtual void e42();
    virtual void e43();
    virtual void e44();

private:
    int m_4[1];
};

class CBrowserMediaListener {
public:
    virtual void mediaChanged();
};

class CBrowserLanguageListener {
public:
    virtual void languageChanged();
};

class CBrowserStateMachine {
public:
    CBrowserStateMachine(CBrowserStateListener *listener);
    void start() __asm__("FUN_0881a6b0");
    void trigger(const int &download) __asm__("FUN_0881bdd8");

private:
    int m_0[53];
};

class CBrowserMediaMgr {
public:
    CBrowserMediaMgr(CBrowserMediaListener *listener);
    void fillAvailableMediaList(int *list) __asm__("FUN_088229b4");

private:
    int m_0[33];
};

class CBrowserActivation {
public:
    CBrowserActivation();
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_0[4];
};

class CBrowserPresCtrl : public CBrowserPresCtrlStub,
                         public CHBDeviceBase,
                         public CBrowserDevCtrl,
                         public CBrowserDevListener,
                         public CDisplayManagementPresCtrl,
                         public CSoftwareDownloadSelection,
                         public CHddMgr,
                         public CHBTimerListener,
                         public CBrowserStateListener,
                         public CBrowserMediaListener,
                         public CBrowserLanguageListener {
public:
    CBrowserPresCtrl();
    virtual ~CBrowserPresCtrl();

private:
    void openDownloadSession() __asm__("FUN_08811b40");
    void showDownload() __asm__("FUN_08811c10");
    void publishState() __asm__("FUN_0881ebf4");

    CBrowserStateMachine m_stateMachine;
    int m_session;
    int m_672;
    int m_state;
    CHBString m_startUrl;
    CHBString m_684;
    int m_688;
    int m_692;
    int m_696;
    CHBString m_700;
    int m_704[7];
    CHBString m_732;
    CHBString m_736;
    CHBString m_740;
    CHBString m_744;
    CHBString m_748;
    CHBString m_752;
    int m_756[17];
    CHBString m_824;
    CHBString m_828;
    CHBString m_832;
    CHBString m_836;
    CHBString m_840;
    CHBString m_844;
    int m_848;
    CHBString m_852;
    int m_856[18];
    CHBString m_928;
    int m_932;
    int m_936;
    int m_940;
    int m_944;
    CBrowserMediaMgr m_mediaMgr;
    CBrowserActivation m_activation;
    CHBString m_nextUrl;
    int m_1096[7];
    CHBString m_1124;
    int m_1128;
    int m_1132;
    int m_1136;
    int m_1140;
    int m_1144[5];
    int m_1164;
    int m_1168[11];
    CHBTimer m_1212;
    CHBTimer m_1228;
    int m_1244;
    int m_1248;
    int m_1252;
    CHBTimer m_1256;
    int m_1272;
    int m_1276;
};

CBrowserPresCtrl::CBrowserPresCtrl()
    : CBrowserDevCtrl(nameBrowserDevCtrl), CDisplayManagementPresCtrl(nameDisplayManagement),
      CSoftwareDownloadSelection(nameDownloadSelection), CHddMgr(nameHddMgr), m_stateMachine(this), m_session(0),
      m_state(18), m_startUrl(startUrl), m_688(0), m_692(0), m_696(0), m_700(emptyText), m_932(0), m_936(1),
      m_940(0), m_944(0), m_mediaMgr(this), m_1128(0), m_1132(0), m_1136(0), m_1140(0), m_1164(0), m_1212(this),
      m_1228(this), m_1244(0), m_1248(300), m_1252(0), m_1256(this), m_1272(1000), m_1276(0)
{
    CHBTrace trace(&browserCtorTrace);
    int download = 0;
    if (trace.isEnabled(64))
        trace.debug(msgStartStopFix);
    m_mediaMgr.fillAvailableMediaList(m_availableMedia);
    CHBString instance(m_activation.name());
    if (trace.isEnabled(64))
        trace.debug(msgInstanceName, instance.c_str());
    if (instance == downloadInstance) {
        openDownloadSession();
        activate(downloadClient, 1, 0, 0);
        showDownload();
        download = 1;
    }
    m_stateMachine.start();
    m_stateMachine.trigger(download);
    publishState();
}
