#ifndef CBTHSHMICTRLCLASS_H
#define CBTHSHMICTRLCLASS_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBList.h"
#include "CEnumName.h"

class CBthsApi {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14();
    virtual int respPhoneEnable(int result, int userData);
    virtual int respSwitchOn(int result, int userData);
    virtual int respSwitchOff(int result, int userData);
    virtual void v18();
    virtual int respReadIMEI(const char *imei, int result, int userData);
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual int respReadSIMID(const char *simId, int result, int userData);
    virtual void v24();
    virtual int respSelectNetworkOperator(int result, int userData);
    virtual void v26(); virtual void v27();
    virtual int respHangupCall(int result, int userData);
    virtual void v29();
    virtual int respGetPinCount(int count, int result, int userData);
    virtual void v31();
    virtual int respAcceptCall(int result, int userData);
    virtual int respSignalQuality(int quality, int ber, int result, int userData);
    virtual int respRegisterState(int state, int result, int userData);
    virtual void v35();
    virtual int respGetCallList(void *calls, int count, int result, int userData);
    virtual void v37();
    virtual int respHandsFreeOnOff(int result, int userData);
    virtual int respMicMuteOnOff(int result, int userData);
    virtual int respGetHandsFree(int mode, int result, int userData);
    virtual void v41();
    virtual int respGetPowerState(int state, int simState, int pinRequired, int result, int userData);
    virtual int respMPYRelease(int result, int userData);
    virtual int respGetNetworkOperator(const char *longName, const char *shortName, const char *numeric, int mode, int result, int userData);
    virtual void v45();
    virtual int respResume(int result, int userData);
    virtual int respHold(int result, int userData);
    virtual int respMPYSwap(int result, int userData);
    virtual int respMPYReplace(int result, int userData);
    virtual int respMPYConference(int result, int userData);
    virtual int respReadOperatorList(const void *list, int count, int result, int userData);
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual int eventHandsFreeMode(int mode);
    virtual int eventMicMuteState(int state);
    virtual int eventRegisterState(int state);
    virtual int eventLockState(int state);
    virtual int eventPinCount(int count);
    virtual int eventSignalQuality(int quality, int ber);
    virtual int eventPowerState(int state, int simState, int pinRequired);
    virtual int eventNetworkOperator(const char *longName, const char *shortName, const char *numeric, int mode);
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual int respSmsFolder(int result, int userData);
    virtual int respSmsRead(const void *data, int count, int index, int status, int result, int userData);
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77();
    virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81();
    virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
    virtual void v86(); virtual void v87();
    virtual int respSmsDelete(int result, int userData);
    virtual void v89(); virtual void v90();
    virtual int respSmsStatus(int result, int userData);
    virtual void v92();
    virtual int respServiceCode(int result, int userData);
    virtual int respChangeUnlockCode(int result, int userData);
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98();
    virtual void v99();
    virtual int respCallWaiting(int result, int userData);
    virtual void v101(); virtual void v102();
    virtual int respCLIR(int service, int mode, int result, int userData);
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114();
    virtual int respPbkReadEntry(int book, const void *entries, int count, int more, int result, int userData);
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137();
    virtual int eventSwitchAudio(int on, int reason);
};

class CBthsTimer {
public:
    void start(int ms, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
};

class CBthsHmiCtrl;

class CTelStub {
public:
    int requestNetworkSearch() __asm__("FUN_08824cdc");
    int hold() __asm__("FUN_08824e44");
    int joinCalls() __asm__("FUN_08824e80");
    int acceptCall(const int &replace) __asm__("FUN_08824d5c");
    void callWaiting(const int &mode, unsigned char on) __asm__("FUN_08824f80");
    void clir(const int &mode) __asm__("FUN_0882501c");
    int telPower(const int &on) __asm__("FUN_08825050");

    int m_0[5];
    char *m_data;
    char m_18[0x114 - 0xa4 - 24];
};

struct CBthsApiAccess {
    int bthsId() const { return m_bthsId; }
    CBthsApi *api() const { return m_api; }

    int m_0[5];
    unsigned char m_bthsId;
    int m_18[2];
    CBthsApi *m_api;
};

struct CBthsRequest {
    int m_0[3];
    int m_userData;
    int m_state;
    int m_14;
    int m_maxOperators;
    int m_1c;
    CBthsTimer *m_timer;
};

enum ClirMode { CLIR_DEFAULT, CLIR_ON, CLIR_OFF };

enum CallWaitingMode { CALL_WAITING_OFF, CALL_WAITING_ON, CALL_WAITING_QUERY };

class CBthsHmiCtrl {
public:
    int onSwitchOn(int userData) __asm__("FUN_0882585c");
    int onCallWaiting(CallWaitingMode mode, int on, int userData) __asm__("FUN_08826bc0");
    int onCLIR(ClirMode mode, int userData) __asm__("FUN_08826ce8");
    int onResume(int userData) __asm__("FUN_08827000");
    int onHold(int userData) __asm__("FUN_088270dc");
    int onMPYReplace(int userData) __asm__("FUN_088271b8");
    int onMPYSwap(int userData) __asm__("FUN_0882729c");
    int onMPYConference(int userData) __asm__("FUN_08827378");
    int onAcceptCall(int userData) __asm__("FUN_08827454");
    int onReadOperatorList(int max, int userData) __asm__("FUN_08827cd4");
    void responsePhoneEnable(const int &res) __asm__("FUN_0882a570");
    void responseChangeCode(const int &type, const int &res) __asm__("FUN_0882a68c");
    void responseAcceptCall(const int &res) __asm__("FUN_0882a72c");
    void responseJoinCalls(const int &res) __asm__("FUN_0882a840");
    void responseSwapCalls(const int &res) __asm__("FUN_0882a924");
    void responseHangupCall(const int &res) __asm__("FUN_0882aa7c");
    void responseCLIR(const int &service, const int &mode, const int &res) __asm__("FUN_0882ab90");
    void responseServiceCode(const int &res) __asm__("FUN_0882acb4");
    void responseNetworkRegistration(const int &res) __asm__("FUN_0882ad8c");
    void responseTelPower(const int &res) __asm__("FUN_0882ae60");
    int convertResult(const int &res) __asm__("FUN_0882a42c");
    int releaseCalls(int type) __asm__("FUN_08825658");
    void setServiceRequest(int active) __asm__("FUN_08826b20");

    char m_0[0xa4];
    CTelStub m_stub;
    CBthsApiAccess m_access;
    char m_138[0x57c - 0x138];
    CBthsRequest m_request;
};

#endif
