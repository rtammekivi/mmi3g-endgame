#ifndef CTEMICPHONEAPI_H
#define CTEMICPHONEAPI_H

#pragma interface

#include "CHBString.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

struct CtemicphoneCall {
    int id;
    int state;
    int type;
    int numberType;
    const char *number;
    const char *name;
    int conference;
    int releaseCause;
};

class CtemicphoneapiListener : public CtemicscpapiListener {
public:
    virtual int respUnlock(int rc, CtemicscpCallback *cookie);
    virtual int respDial(int callId, int rc, CtemicscpCallback *cookie);
    virtual int respHangup(int rc, CtemicscpCallback *cookie);
    virtual int respLockState(int state, int rc, CtemicscpCallback *cookie);
    virtual int respSimState(int state, int rc, CtemicscpCallback *cookie);
    virtual int respHangupAll(int rc, CtemicscpCallback *cookie);
    virtual int respSignalQuality(int rssi, int ber, int rc, CtemicscpCallback *cookie);
    virtual int respRegisterState(int state, int rc, CtemicscpCallback *cookie);
    virtual int respSendDTMF(int rc, CtemicscpCallback *cookie);
    virtual int respCallList(int rc, CtemicscpCallback *cookie, CtemicphoneCall *calls,
                              int count);
    virtual int respHandsfree(int muted, int rc, CtemicscpCallback *cookie);
    virtual int respCradleState(int state, int rc, CtemicscpCallback *cookie);
    virtual int respPowerState(int state, int rc, CtemicscpCallback *cookie);
    virtual int respMPYReplace(int rc, CtemicscpCallback *cookie);
    virtual int respMPYReject(int rc, CtemicscpCallback *cookie);
    virtual int respMemoryDial(int callId, int rc, CtemicscpCallback *cookie);
    virtual int respResume(int rc, CtemicscpCallback *cookie);
    virtual int respHold(int rc, CtemicscpCallback *cookie);
    virtual int respMPYSwap(int rc, CtemicscpCallback *cookie);
    virtual int respMPYConference(int rc, CtemicscpCallback *cookie);
    virtual int respNetworkOperator(const char *code, const char *name, const char *shortName, int rc,
                                    CtemicscpCallback *cookie);
    virtual int respSMSReceived(int index, int storage, int rc, CtemicscpCallback *cookie);
    virtual int respSMSReadProperty(int total, int used, int rc, CtemicscpCallback *cookie);
    virtual int respSMSPeekDetail(const char *text, const char *serviceCenter, const char *name,
                               const char *number, int year, int month, int day, int hour, int minute,
                               int second, int timezone, int status, int rc, CtemicscpCallback *cookie);
    virtual int respSMSDelete(int rc, CtemicscpCallback *cookie);
    virtual int respSMSReadDetail(const char *text, const char *serviceCenter, const char *name,
                               const char *number, int year, int month, int day, int hour, int minute,
                               int second, int timezone, int status, int rc, CtemicscpCallback *cookie);
    virtual int respReadSIMID(const char *id, int rc, CtemicscpCallback *cookie);
    virtual int respReadIMEI(const char *imei, int rc, CtemicscpCallback *cookie);
    virtual int respReadIMSI(const char *imsi, int rc, CtemicscpCallback *cookie);
    virtual int respInbandRinging(int mode, int rc, CtemicscpCallback *cookie);
    virtual int respEchoCancellation(int mode, int rc, CtemicscpCallback *cookie);
    virtual int respVoiceMailNumber(const char *number, int type, int rc, CtemicscpCallback *cookie);
    virtual int respMPYSelect(int rc, CtemicscpCallback *cookie);
    virtual int respMPYCallTransfer(int rc, CtemicscpCallback *cookie);
    virtual int respCLIR(int rc, CtemicscpCallback *cookie);
    virtual int respCallWaiting(int rc, CtemicscpCallback *cookie);
    virtual int respCLIRStatus(int status, int mode, int rc, CtemicscpCallback *cookie);
    virtual int respCallWaitingStatus(int status, int serviceClass, int rc, CtemicscpCallback *cookie);
    virtual int respSwitchOnOff(int rc, CtemicscpCallback *cookie);
    virtual int respBatteryCharge(int charge, int rc, CtemicscpCallback *cookie);
    virtual int respSMSSendPDU(int reference, int rc, CtemicscpCallback *cookie);
};

class Ctemicphoneapi : public Ctemicscpapi {
public:
    Ctemicphoneapi(const char *threadName, const char *connection, const char *service);
    virtual ~Ctemicphoneapi();
    virtual char **ctrlStrings() __asm__("FUN_092337e0");
    virtual const char *name() __asm__("FUN_092337a4");
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback) __asm__("FUN_09233910");
    virtual void registered() __asm__("FUN_0923378c");
    virtual const char *getVersion() __asm__("FUN_092337c4");
    virtual int onUnlock(CtemicscpCallback *cookie, int type, const CHBString &code) __asm__("FUN_0923513c");
    virtual int onGetLockState(CtemicscpCallback *cookie) __asm__("FUN_09235318");
    virtual int onDial(CtemicscpCallback *cookie, const CHBString &number) __asm__("FUN_092358b8");
    virtual int onRedial(CtemicscpCallback *cookie) __asm__("FUN_092359cc");
    virtual int onHangup(CtemicscpCallback *cookie, int callId) __asm__("FUN_09235b5c");
    virtual int onHangupAll(CtemicscpCallback *cookie) __asm__("FUN_09235cc0");
    virtual int onAccept(CtemicscpCallback *cookie) __asm__("FUN_09235cd0");
    virtual int onGetSignalQuality(CtemicscpCallback *cookie) __asm__("FUN_09235e18");
    virtual int onGetRegisterState(CtemicscpCallback *cookie) __asm__("FUN_09235fd8");
    virtual int onSendDTMF(CtemicscpCallback *cookie, const CHBString &sequence) __asm__("FUN_092361f4");
    virtual int onGetCallList(CtemicscpCallback *cookie) __asm__("FUN_09236358");
    virtual int onSetHandsfree(CtemicscpCallback *cookie, int muted) __asm__("FUN_09236ee8");
    virtual int onGetHandsfree(CtemicscpCallback *cookie) __asm__("FUN_09236dd8");
    virtual int onGetPowerState(CtemicscpCallback *cookie) __asm__("FUN_0923715c");
    virtual int onGetCradleState(CtemicscpCallback *cookie) __asm__("FUN_09237364");
    virtual int onMPYReplace(CtemicscpCallback *cookie) __asm__("FUN_092379d8");
    virtual int onMPYReject(CtemicscpCallback *cookie) __asm__("FUN_09237b6c");
    virtual int onGetNetworkOperator(CtemicscpCallback *cookie) __asm__("FUN_09237544");
    virtual int onMemoryDial(CtemicscpCallback *cookie, int index) __asm__("FUN_09238350");
    virtual int onResume(CtemicscpCallback *cookie) __asm__("FUN_0923851c");
    virtual int onHold(CtemicscpCallback *cookie) __asm__("FUN_09238680");
    virtual int onMPYSwap(CtemicscpCallback *cookie) __asm__("FUN_09237e94");
    virtual int onMPYConference(CtemicscpCallback *cookie) __asm__("FUN_092381bc");
    virtual int onSMSPeekDetail(CtemicscpCallback *cookie, int index) __asm__("FUN_092387d8");
    virtual int onSMSReadProperty(CtemicscpCallback *cookie, int storage) __asm__("FUN_09234ecc");
    virtual int onSMSDelete(CtemicscpCallback *cookie, int index) __asm__("FUN_09238c50");
    virtual int onSMSReadDetail(CtemicscpCallback *cookie, int index) __asm__("FUN_09238e00");
    virtual int onSMSSendPDU(CtemicscpCallback *cookie, const CHBString &pdu) __asm__("FUN_0923a0b0");
    virtual int onReadSIMID(CtemicscpCallback *cookie) __asm__("FUN_09239278");
    virtual int onReadIMEI(CtemicscpCallback *cookie) __asm__("FUN_0923933c");
    virtual int onReadIMSI(CtemicscpCallback *cookie) __asm__("FUN_09239400");
    virtual int onReadAll(CtemicscpCallback *cookie) __asm__("FUN_092394c4");
    virtual int onGetInbandRinging(CtemicscpCallback *cookie) __asm__("FUN_0923975c");
    virtual int onGetEchoCancellation(CtemicscpCallback *cookie) __asm__("FUN_0923992c");
    virtual int onGetVoiceMailNumber(CtemicscpCallback *cookie) __asm__("FUN_092377ac");
    virtual int onMPYSelect(CtemicscpCallback *cookie, int callId) __asm__("FUN_09238028");
    virtual int onMPYCallTransfer(CtemicscpCallback *cookie) __asm__("FUN_09237d00");
    virtual int onCLIR(CtemicscpCallback *cookie, int action, int mode) __asm__("FUN_09239ae8");
    virtual int onCallWaiting(CtemicscpCallback *cookie, int action, int serviceClass) __asm__("FUN_09239ce4");
    virtual int onSwitchOn(CtemicscpCallback *cookie) __asm__("FUN_09235650");
    virtual int onSwitchOff(CtemicscpCallback *cookie) __asm__("FUN_09235784");
    virtual int onGetBatteryCharge(CtemicscpCallback *cookie) __asm__("FUN_09239f18");
    virtual void respUnlock(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092352bc");
    virtual void respDial(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235ac8");
    virtual void respHangup(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235c64");
    virtual void respLockState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092353f0");
    virtual void respSimState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235548");
    virtual void respHangupAll(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235dbc");
    virtual void respRegisterState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092360c4");
    virtual void respSignalQuality(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235f04");
    virtual void respSendDTMF(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092362fc");
    virtual void respCallList(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09236444");
    virtual void respHandsfree(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237018");
    virtual void respPowerState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237248");
    virtual void respCradleState(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237450");
    virtual void respNetworkOperator(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923764c");
    virtual void respMPYReplace(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237ae0");
    virtual void respMPYReject(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237c74");
    virtual void respMemoryDial(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09238478");
    virtual void respHold(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923877c");
    virtual void respResume(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09238624");
    virtual void respMPYSwap(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237f9c");
    virtual void respMPYConference(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092382c4");
    virtual void respSMSPeekDetail(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923892c");
    virtual void respSMSReadProperty(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235054");
    virtual void respSMSDelete(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09238da4");
    virtual void respSMSReadDetail(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09238f54");
    virtual void respSMSSendPDU(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923a1bc");
    virtual void respReadSIMID(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09239528");
    virtual void respReadIMEI(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092395e4");
    virtual void respReadIMSI(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092396a0");
    virtual void respInbandRinging(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09239848");
    virtual void respEchoCancellation(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09239a18");
    virtual void respVoiceMailNumber(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_092378b4");
    virtual void respMPYSelect(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09238130");
    virtual void respMPYCallTransfer(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09237e08");
    virtual void respCLIR(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09239c88");
    virtual void respCallWaiting(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09239ebc");
    virtual void respSwitchOn(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_09235728");
    virtual void respSwitchOff(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923585c");
    virtual void respBatteryCharge(CtemicphoneapiListener *listener, GCFStruct *gcf, CtemicscpCallback *cookie)
        __asm__("FUN_0923a00c");
    virtual void eventCallList(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a270");
    virtual void eventRegisterState(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a28a");
    virtual void eventLockState(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a2a4");
    virtual void eventSimState(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a2be");
    virtual void eventSignalQuality(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a2d8");
    virtual void eventHandsfree(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a2f2");
    virtual void eventPowerState(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a30c");
    virtual void eventCradleState(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a326");
    virtual void eventNetworkOperator(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a340");
    virtual void eventSMSReceived(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a390");
    virtual void eventInbandRinging(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a35a");
    virtual void eventEchoCancellation(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a374");
    virtual void eventCLIR(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a4c4");
    virtual void eventCallWaiting(CtemicphoneapiListener *listener, GCFStruct *gcf) __asm__("FUN_0923a660");
    virtual void setEventDestination() __asm__("FUN_09236ce8");
    virtual void respSetEventDestination(GCFStruct *gcf) __asm__("FUN_09236ca0");
    virtual int getErrorCode(GCFStruct *gcf) __asm__("FUN_09234da4");
    virtual int getCallid(int *callId, GCFStruct *gcf) __asm__("FUN_09234d04");
    virtual CtemicphoneCall *getCallList(GCFStruct *gcf, int *count) __asm__("FUN_09236508");

    CHBString *m_connection;
    CHBString *m_service;
    CHBString *m_mostConnection;
    char **m_ctrlStrings;
    int m_156;
    int m_muted;
    int m_redialId;
};

#endif
