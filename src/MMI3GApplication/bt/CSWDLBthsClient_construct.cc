/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-cse-skip-blocks -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CSwdlTargetBaseC2ERK9CHBStringiiii=0x086b2828 _ZN11CSwdlIocJobC2EPKc=0x086c070c _ZN24CSPHBtPresCtrlClientBaseC2EPv=0x09138264 _ZTV15CSWDLBthsClient=0x0965fdec _ZN15CSWDLBthsClientC1EiRK15CSWDLBthsConfig=0x08831a60 _ZN18CBthsDeviceVersionC1Ev=0x086cfdfc _ZN10CBthsTimerC1EP11CSwdlEvents=0x08094968 _ZN15CBthsStringListC1Ev=0x080642b0 _ZN13CBthsFileListC1Ev=0x08085636 _ZN12CBthsIntListC1Ev=0x08073e7c _ZN15CSWDLBthsConfigC1ERKS_=0x08831848 _ZN15CSWDLBthsConfigD1Ev=0x08831444 _ZN11CBthsSMSObjC1EPvRK15CSWDLBthsConfig=0x0883080c */
#include "CSwdlIocTarget.h"
#include "CSPHBtPresCtrlClientBase.h"
#include "CHBTrace.h"

extern const char s_deviceName[] __asm__("s_09660818");
extern const char s_iocJob[] __asm__("s_09660820");
extern const char s_presCtrl[] __asm__("s_0966083c");
extern const char s_construct[] __asm__("s_09660850");
extern const CHBTraceInfo s_traceConstruct __asm__("d_09cfd118");

struct CSWDLBthsConfig {
    CSWDLBthsConfig(const CSWDLBthsConfig &other);
    ~CSWDLBthsConfig();

    int m_0[21];
};

struct CBthsSMSObj {
    CBthsSMSObj(void *owner, const CSWDLBthsConfig &config);
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

    int m_0[30];
};

struct CBthsTimer {
    CBthsTimer(CSwdlEvents *listener);

    int m_0[3];
};

struct CBthsDownloadState {
    CBthsDownloadState() : m_4(0), m_8(0), m_12(0), m_16(0), m_24(0), m_40(0), m_44(0) {}
    void reset() { m_32 = m_36 = 0; }

    int m_0, m_4, m_8, m_12, m_16, m_20, m_24, m_28, m_32, m_36, m_40, m_44;
};

struct CBthsDeviceVersion {
    CBthsDeviceVersion();

    int m_0[23];
};

struct CBthsStringList {
    CBthsStringList();

    int m_0[4];
};

struct CBthsFileList {
    CBthsFileList();

    int m_0[4];
};

struct CBthsIntList {
    CBthsIntList();

    int m_0[4];
};

class CSWDLBthsClient : public CSwdlTargetBase, public CSwdlIocJob, public CSPHBtPresCtrlClientBase {
public:
    CSWDLBthsClient(int id, const CSWDLBthsConfig &config);
    virtual ~CSWDLBthsClient();
    virtual void onBluetooth0();
    virtual void onBluetooth1();
    virtual void onBluetooth2();
    virtual void onBluetooth3();
    virtual void onBluetooth4();
    virtual void onBluetooth5();
    virtual void onBluetooth6();
    virtual void onBluetooth7();
    virtual void onBluetooth8();
    virtual void onBluetooth9();
    virtual void onBluetooth10();

private:
    void init() __asm__("FUN_088319cc");

    CBthsSMSObj *m_worker;
    CBthsDeviceVersion m_version;
    CBthsTimer m_timer;
    CBthsDownloadState m_state;
    CBthsStringList m_492;
    CBthsFileList m_508;
    CBthsIntList m_524;
    CBthsIntList m_540;
    int m_556;
    int m_560;
    int m_564;
};

CSWDLBthsClient::CSWDLBthsClient(int id, const CSWDLBthsConfig &config)
    : CSwdlTargetBase(CHBString(s_deviceName), id, 0, 0, 512), CSwdlIocJob(s_iocJob),
      CSPHBtPresCtrlClientBase(const_cast<char *>(s_presCtrl)), m_timer(this), m_556(0), m_560(0), m_564(0)
{
    CHBTrace trace(&s_traceConstruct);
    CBthsDownloadState &state = m_state;
    trace.info(s_construct, id);
    m_worker = new CBthsSMSObj(this, CSWDLBthsConfig(config));
    init();
    state.reset();
    setNotification(0xc0000000, 1);
    setReady(1);
}
