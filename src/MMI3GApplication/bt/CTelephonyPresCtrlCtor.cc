/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN22CTelephonyPresCtrlStubC2Ev=0x091b2894 _ZN13CIOControllerC2EPKc=0x0918090c _ZN18CBluetoothPresCtrlC2EPKc=0x0913334c _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN13CHBDeviceBaseC2Ev=0x08075388 _ZN25CTelephonyDevCtrlListenerC2Ev=0x089836e8 _ZN18CBluetoothListenerC2Ev=0x0913c34c _ZN19CCarServicePresCtrlC2EPKc=0x0916012c _ZN18CTelephonyPresCtrlC1Ev=0x08981ac8 _ZTV18CTelephonyPresCtrl=0x096f3f6c _ZN19CBTTelephonyDevCtrlC1EP18CTelephonyPresCtrlPKci=0x08993aac _ZN20CNADTelephonyDevCtrlC1EP18CTelephonyPresCtrlPKci=0x0899349c _ZN10CBluePhoneC1EP18CTelephonyPresCtrlPKc=0x0899053c _ZN9CNADPhoneC1EP18CTelephonyPresCtrlPKc=0x0898d4fc _ZN15CCallFSMActionsC1EP18CTelephonyPresCtrl=0x08998aa0 _ZN16CPhoneFSMActionsC1EP18CTelephonyPresCtrl=0x08995bac _ZN19CTelephonyCallTableC1Ev=0x0898cd2c _ZN18CTelephonyServicesC1EP18CTelephonyPresCtrl=0x089a291c _ZN18CTelephonySettingsC1EP18CTelephonyPresCtrl=0x0899cb14 _ZN19CTelephonyCallListsC1EP18CTelephonyPresCtrl=0x08989b64 _ZN13CTelephonySimC1EP18CTelephonyPresCtrl=0x08988080 _ZN23CTelephonySupplementaryC1EP18CTelephonyPresCtrl=0x089885b8 _ZN17CTelephonyNetworkC1EP18CTelephonyPresCtrl=0x08986e6c _ZN18CTelephonyMessagesC1EP18CTelephonyPresCtrl=0x089840e4 _ZN15CTelephonyAudioC1Ei=0x08984020 _ZN24CTelephonyPresCtrlTracerC1EP18CTelephonyPresCtrl=0x089851ac _ZN18STelephonyDialDataC1Ev=0x08732720 _ZN15CTelephonyDebugC1EP18CTelephonyPresCtrl=0x08983d98 _ZN8CCallFSMC1EP15CCallFSMActions=0x092220d8 _ZN9CPhoneFSMC1EP16CPhoneFSMActions=0x0921aeb8 _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN16STelephonyStatusC1Ev=0x08736698 _ZN16STelephonyStatusD1Ev=0x08736718 _ZN10SIOContextC1Ei=0x08386b84 _ZN10SIOContextD1Ev=0x0835cd58 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo telephonyCtorTrace __asm__("d_09d06374");
extern const char nameIOController[] __asm__("s_096f70c0");
extern const char nameBluetoothPresCtrl[] __asm__("s_096f70d0");
extern const char nameCarService[] __asm__("s_096f70e4");
extern const char nameBTDevCtrl[] __asm__("s_096f70f8");
extern const char nameNADDevCtrl[] __asm__("s_096f710c");
extern const char nameBluePhone[] __asm__("s_096f7120");
extern const char nameNADPhone[] __asm__("s_096f712c");
extern const char nameSpeechIO[] __asm__("s_096f7138");
extern const char nameMicrophone[] __asm__("s_096f7148");
extern const char msgStarted[] __asm__("s_096f715c");
extern const char msgEmergencyNumber[] __asm__("s_096f6908");
extern const char *emergencyNumbers[] __asm__("d_09a5044c");
extern const int startupTimerMode __asm__("d_093d7ab4");

class CTelephonyPresCtrl;
class CBluetoothDevice;
class CSpeechIODevCtrl;
class CMicrophoneDevCtrl;
extern CTelephonyPresCtrl *telephonyPresCtrl __asm__("d_09a50458");
CBluetoothDevice *connectBluetooth(const char *name) __asm__("FUN_0913bc44");
CSpeechIODevCtrl *connectSpeechIO(const char *name) __asm__("FUN_089c82ac");
CMicrophoneDevCtrl *connectMicrophone(const char *name) __asm__("FUN_08fb5e9c");
int startSpeechIO(const char *name) __asm__("FUN_089c8290");
int startMicrophone(const char *name) __asm__("FUN_08fb5e80");
void setTelephonyReady(int ready, int reason) __asm__("FUN_09027f24");

class CStringList {
public:
    CStringList();
    ~CStringList();
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

struct STelephonyStatus {
    STelephonyStatus();
    ~STelephonyStatus();

    int m_state;
    int m_4[3];
};

struct SIOContext {
    SIOContext(int id);
    ~SIOContext();

    int m_0[4];
};

class CTelephonyPresCtrlStub {
public:
    CTelephonyPresCtrlStub();
    virtual ~CTelephonyPresCtrlStub();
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
    void setEmergencyNumbers(const CStringList &numbers) __asm__("FUN_091b40dc");
    void setPhoneCount(int count) __asm__("FUN_091b413c");
    void setNetworkMode(const int &mode) __asm__("FUN_091b4178");
    void setActivationState(const int &state) __asm__("FUN_091b42d8");
    void setStatus(const STelephonyStatus &status) __asm__("FUN_091b4614");

private:
    int m_4[127];
};

class CProxyListener {
public:
    virtual ~CProxyListener();
    virtual void p2();
    virtual void p3();

private:
    int m_4[2];
};

class CIOControllerBase {
public:
    virtual ~CIOControllerBase();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual void i5();
    virtual void i6();
    virtual void i7();
    virtual void i8();

private:
    int m_4[3];
};

class CIOController : public CIOControllerBase, public CProxyListener {
public:
    CIOController(const char *name);
    virtual ~CIOController();
    void setNotify(unsigned id, int on) __asm__("FUN_09180af4");
    void registerClient(int device, int channel, int mode, const SIOContext &context) __asm__("FUN_088075dc");
};

class CBluetoothPresCtrlBase {
public:
    virtual ~CBluetoothPresCtrlBase();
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
    virtual void b22();
    virtual void b23();
    virtual void b24();
    virtual void b25();
    virtual void b26();
    virtual void b27();
    virtual void b28();
    virtual void b29();
    virtual void b30();
    virtual void b31();
    virtual void b32();
    virtual void b33();
    virtual void b34();
    virtual void b35();
    virtual void b36();
    virtual void b37();
    virtual void b38();
    virtual void b39();
    virtual void b40();
    virtual void b41();
    virtual void b42();
    virtual void b43();
    virtual void b44();
    virtual void b45();
    virtual void b46();
    virtual void b47();
    virtual void b48();

private:
    int m_4[3];
};

class CBluetoothPresCtrl : public CBluetoothPresCtrlBase, public CProxyListener {
public:
    CBluetoothPresCtrl(const char *name);
    virtual ~CBluetoothPresCtrl();
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void t2();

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

class CTelephonyDevCtrlListener {
public:
    CTelephonyDevCtrlListener();
    virtual ~CTelephonyDevCtrlListener();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();

private:
    int m_4[77];
};

class CBluetoothListener {
public:
    CBluetoothListener();
    virtual ~CBluetoothListener();
    virtual void n2();

private:
    int m_4[3];
};

class CCarServicePresCtrlBase {
public:
    virtual ~CCarServicePresCtrlBase();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual void c5();
    virtual void c6();
    virtual void c7();
    virtual void c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20();
    virtual void c21();
    virtual void c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26();
    virtual void c27();
    virtual void c28();
    virtual void c29();
    virtual void c30();
    virtual void c31();

private:
    int m_4[3];
};

class CCarServicePresCtrl : public CCarServicePresCtrlBase, public CProxyListener {
public:
    CCarServicePresCtrl(const char *name);
    virtual ~CCarServicePresCtrl();
    void setNotify(unsigned id, int on) __asm__("FUN_09160314");
};

class CBTTelephonyDevCtrl {
public:
    CBTTelephonyDevCtrl(CTelephonyPresCtrl *presCtrl, const char *name, int kind);

private:
    int m_0[15];
};

class CNADTelephonyDevCtrl {
public:
    CNADTelephonyDevCtrl(CTelephonyPresCtrl *presCtrl, const char *name, int kind);

private:
    int m_0[9];
};

class CBluePhone {
public:
    CBluePhone(CTelephonyPresCtrl *presCtrl, const char *name);

private:
    int m_0[24];
};

class CNADPhone {
public:
    CNADPhone(CTelephonyPresCtrl *presCtrl, const char *name);

private:
    int m_0[24];
};

class CCallFSMActions {
public:
    CCallFSMActions(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[3];
};

class CCallFSM {
public:
    CCallFSM(CCallFSMActions *actions);
    void start() __asm__("FUN_09227b64");

    int m_0[134];
    int m_state;
    int m_540[15];
};

class CPhoneFSMActions {
public:
    CPhoneFSMActions(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[54];
};

class CPhoneFSM {
public:
    CPhoneFSM(CPhoneFSMActions *actions);
    void start() __asm__("FUN_0921a9f0");

    int m_0[45];
    int m_state;
    int m_184[8];
};

class CTelephonyCallTable {
public:
    CTelephonyCallTable();

private:
    int m_0[72];
};

class CTelephonyServices {
public:
    CTelephonyServices(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[189];
};

class CTelephonySettings {
public:
    CTelephonySettings(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[48];
};

class CTelephonyCallLists {
public:
    CTelephonyCallLists(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[133];
};

class CTelephonySim {
public:
    CTelephonySim(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[17];
};

class CTelephonySupplementary {
public:
    CTelephonySupplementary(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[32];
};

class CTelephonyNetwork {
public:
    CTelephonyNetwork(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[9];
};

class CTelephonyMessages {
public:
    CTelephonyMessages(CTelephonyPresCtrl *presCtrl);
    void setCount(int count) __asm__("FUN_0919a178");
    void setUnread(int unread) __asm__("FUN_0919a1b4");
    void setState(const int &state) __asm__("FUN_0919a138");
    void setMemory(const int &memory) __asm__("FUN_0919a0f8");

private:
    int m_0[42];
};

class CTelephonyAudio {
public:
    CTelephonyAudio(int size);
    void setMute(int mute) __asm__("FUN_091b5760");
    void setHandset(int handset) __asm__("FUN_091b5724");

private:
    int m_0[35];
};

class CTelephonyPresCtrlTracer {
public:
    CTelephonyPresCtrlTracer(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[15];
};

class STelephonyDialData {
public:
    STelephonyDialData();

private:
    int m_0[6];
};

class CTelephonyDebug {
public:
    CTelephonyDebug(CTelephonyPresCtrl *presCtrl);

private:
    int m_0[31];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    void start(int milliseconds, int mode) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CTelephonyPresCtrl : public CTelephonyPresCtrlStub,
                           public CIOController,
                           public CBluetoothPresCtrl,
                           public CHBTimerListener,
                           public CHBDeviceBase,
                           public CTelephonyDevCtrlListener,
                           public CBluetoothListener,
                           public CCarServicePresCtrl {
public:
    CTelephonyPresCtrl();
    virtual ~CTelephonyPresCtrl();

private:
    static CHBTimerListener *timerListener(CTelephonyPresCtrl *self) { return self; }
    void startDevices() __asm__("FUN_089819e8");

    CBTTelephonyDevCtrl m_btDevCtrl;
    CNADTelephonyDevCtrl m_nadDevCtrl;
    int m_1056;
    CBluePhone m_bluePhone;
    CNADPhone m_nadPhone;
    CNADPhone *m_activePhone;
    CCallFSMActions m_callActions;
    CCallFSM *m_callFSM;
    CPhoneFSMActions m_phoneActions;
    CPhoneFSM *m_phoneFSM;
    CBluetoothDevice *m_bluetooth;
    CTelephonyCallTable m_1496;
    CTelephonyServices m_1784;
    CTelephonySettings m_2540;
    CTelephonyCallLists m_2732;
    CTelephonySim m_3264;
    CTelephonySupplementary m_3332;
    CTelephonyNetwork m_3460;
    CTelephonyMessages m_messages;
    CSpeechIODevCtrl *m_speechIO;
    CMicrophoneDevCtrl *m_microphone;
    CTelephonyAudio m_audio;
    CHBTimer m_3812;
    CHBTimer m_3828;
    CTelephonyPresCtrlTracer m_tracer;
    int m_3904;
    int m_3908;
    STelephonyDialData m_3912;
    int m_3936;
    int m_3940;
    int m_3944;
    int m_3948;
    int m_3952;
    int m_3956;
    CTelephonyDebug m_3960;
    int m_4084;
    CHBTimer m_4088;
    int m_4104;
};

CTelephonyPresCtrl::CTelephonyPresCtrl()
    : CIOController(nameIOController), CBluetoothPresCtrl(nameBluetoothPresCtrl), CCarServicePresCtrl(nameCarService),
      m_btDevCtrl(this, nameBTDevCtrl, 2), m_nadDevCtrl(this, nameNADDevCtrl, 1), m_1056(0), m_bluePhone(this, nameBluePhone),
      m_nadPhone(this, nameNADPhone), m_activePhone(0), m_callActions(this), m_callFSM(new CCallFSM(&m_callActions)),
      m_phoneActions(this), m_phoneFSM(new CPhoneFSM(&m_phoneActions)), m_bluetooth(connectBluetooth(nameBluetoothPresCtrl)), m_1784(this),
      m_2540(this), m_2732(this), m_3264(this), m_3332(this),
      m_3460(this), m_messages(this), m_speechIO(connectSpeechIO(nameSpeechIO)), m_microphone(connectMicrophone(nameMicrophone)),
      m_audio(8), m_3812(timerListener(this)), m_3828(timerListener(this)), m_tracer(this),
      m_3904(0), m_3908(0), m_3936(0), m_3940(0),
      m_3944(-1), m_3948(1), m_3952(0), m_3960(this),
      m_4084(0), m_4088(timerListener(this)), m_4104(0)
{
    CHBTrace trace(&telephonyCtorTrace);
    trace.info(msgStarted);
    setTelephonyReady(0, 0);
    CStringList numbers;
    for (int i = 0; emergencyNumbers[i]; i++) {
        trace.info(msgEmergencyNumber, i, emergencyNumbers[i]);
        numbers.append(CHBString(emergencyNumbers[i]));
    }
    setEmergencyNumbers(numbers);
    m_activePhone = &m_nadPhone;
    setPhoneCount(8);
    STelephonyStatus status;
    status.m_state = 0;
    setStatus(status);
    setActivationState(13);
    setNetworkMode(2);
    m_audio.setMute(0);
    m_audio.setHandset(0);
    m_messages.setCount(0);
    m_messages.setUnread(0);
    m_messages.setState(3);
    m_messages.setMemory(0);
    m_callFSM->start();
    m_callFSM->m_state = 0;
    m_phoneFSM->start();
    m_phoneFSM->m_state = 13;
    CCarServicePresCtrl::setNotify(0xc0000000, 1);
    startDevices();
    startSpeechIO(nameSpeechIO);
    startMicrophone(nameMicrophone);
    CIOController::setNotify(0x80000000, 1);
    SIOContext context(0);
    registerClient(2, 1, 3, context);
    m_4088.start(90000, startupTimerMode);
    telephonyPresCtrl = this;
}
