/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZTV12CSSSPresCtrl=0x096f31fc _ZN12CSSSPresCtrlC1Ev=0x0897b6ec _ZN16CSSSPresCtrlStubC2Ev=0x091afaf0 _ZN18CSpeechHmiListenerC2Ev=0x089c9d7c _ZN12CHddListenerC2Ev=0x0852ce94 _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN16CDiagnoseServiceC2EPKc=0x09086760 _ZN12CTTSListenerC2Ev=0x087386a8 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo speechPresCtrlTrace __asm__("d_09d06048");
extern const char nameDiagnoseService[] __asm__("s_096f3ccc");
extern const char nameSpeechDevice[] __asm__("s_096f3ce4");
extern const char nameTTSPresCtrl[] __asm__("s_096f3cf4");
extern const char nameSpeechIODevCtrl[] __asm__("s_096f3d04");
extern const char nameHddManager[] __asm__("s_096f3d14");
extern const char speechDataPath[] __asm__("s_096f3b24");
extern const char msgStarted[] __asm__("s_096f3d20");
extern const char msgNotify[] __asm__("s_096f3d34");

class CSSSPresCtrlStub {
public:
    CSSSPresCtrlStub();
    virtual ~CSSSPresCtrlStub();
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
    void setReady(const int &ready) __asm__("FUN_091afe7c");

private:
    int m_4[33];
};

class CSpeechHmiListener {
public:
    CSpeechHmiListener();
    virtual ~CSpeechHmiListener();
    virtual void h2();

private:
    int m_4[3];
};

class CHddListener {
public:
    CHddListener();
    virtual ~CHddListener();
    virtual void d2();

private:
    int m_4[3];
};

class CHBDeviceBase {
public:
    CHBDeviceBase();
    virtual ~CHBDeviceBase();

private:
    int m_4[4];
};

class CDiagnoseServiceListener {
public:
    virtual ~CDiagnoseServiceListener();
    virtual void l2();
    virtual void l3();

private:
    int m_4[2];
};

class CDiagnoseServiceBase {
public:
    virtual ~CDiagnoseServiceBase();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void b8();
    virtual void b9();
    virtual void b10();
    virtual void b11();
    virtual void b12();
    virtual void b13();
    virtual void b14();
    virtual void b15();
    virtual void b16();
    virtual void b17();
    virtual void b18();
    virtual void b19();
    virtual void b20();
    virtual void b21();

private:
    int m_4[3];
};

class CDiagnoseService : public CDiagnoseServiceBase, public CDiagnoseServiceListener {
public:
    CDiagnoseService(const char *name);
    virtual ~CDiagnoseService();
    void setSupported(unsigned id, int supported) __asm__("FUN_09086948");
};

class CTTSListener {
public:
    CTTSListener();
    virtual ~CTTSListener();
    virtual void t2();

private:
    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();

private:
    int m_4[3];
};

class CSpeechHmiDevice {
public:
    void notify(unsigned id, CSpeechHmiListener *listener) __asm__("FUN_089c97a8");
};

class CTTSPresCtrl {
public:
    int setPriority(CTTSListener *listener, const int &priority) __asm__("FUN_08737c84");
    void notify(unsigned id, CTTSListener *listener) __asm__("FUN_08737bf4");
};

class CSpeechIODevCtrl;

class CHddManager {
public:
    void notify(unsigned id, CHddListener *listener) __asm__("FUN_0852bd30");
};

CSpeechHmiDevice *speechHmiDevice(const char *name) __asm__("FUN_089c9734");
CTTSPresCtrl *ttsPresCtrl(const char *name) __asm__("FUN_08737b20");
CSpeechIODevCtrl *speechIODevCtrl(const char *name) __asm__("FUN_089c82ac");
CHddManager *hddManager(const char *name) __asm__("FUN_0852bc30");
int connectTTSPresCtrl(const char *name) __asm__("FUN_08737b04");
int connectSpeechIODevCtrl(const char *name) __asm__("FUN_089c8290");

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);

private:
    int m_0[4];
};

class CSSSPresCtrl : public CSSSPresCtrlStub, public CSpeechHmiListener, public CHddListener, public CHBDeviceBase,
                     public CDiagnoseService, public CTTSListener, public CHBTimerListener {
public:
    CSSSPresCtrl();
    virtual ~CSSSPresCtrl();

private:
    void readSpeechData() __asm__("FUN_0897af0c");

    CSpeechHmiDevice *m_speechDevice;
    CTTSPresCtrl *m_tts;
    CSpeechIODevCtrl *m_speechIO;
    CHddManager *m_hddManager;
    CHBString m_dataPath;
    int m_268;
    int m_272;
    CHBTimer m_timer;
};

CSSSPresCtrl::CSSSPresCtrl()
    : CDiagnoseService(nameDiagnoseService),
      m_speechDevice(speechHmiDevice(nameSpeechDevice)),
      m_tts(ttsPresCtrl(nameTTSPresCtrl)),
      m_speechIO(speechIODevCtrl(nameSpeechIODevCtrl)),
      m_hddManager(hddManager(nameHddManager)),
      m_dataPath(speechDataPath),
      m_268(0),
      m_272(0),
      m_timer(this)
{
    CHBTrace trace(&speechPresCtrlTrace);
    trace.info(msgStarted);
    setReady(0);
    trace.info(msgNotify);
    m_speechDevice->notify(0xc0000000, this);
    m_speechDevice->notify(0x80000000, this);
    m_hddManager->notify(0xc0000000, this);
    connectTTSPresCtrl(nameTTSPresCtrl);
    m_tts->setPriority(this, 3);
    m_tts->notify(1, this);
    connectSpeechIODevCtrl(nameSpeechIODevCtrl);
    setSupported(0x80000002, 1);
    readSpeechData();
}
