#ifndef CTEMICBTHSAPI_H
#define CTEMICBTHSAPI_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CHBList.h"
#include "CGcfMessage.h"
#include "CGScpApi.h"

extern "C" {
void *hbMemset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
int hbSprintf(char *text, const char *format, ...) __asm__("FUN_0804d19c");
int GCFFV_GetListSize(GCFFV *list, unsigned *count) __asm__("FUN_0804d27c");
int GCFStruct_AppendFVListFV(GCFFV *list, GCFFV *fv) __asm__("FUN_0804c268");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int GCFStruct_ReplyFromCall(GCFStruct *call, GCFStruct **reply) __asm__("FUN_0804c508");
}

struct CBthsEnumName {
    int value;
    const char *name;
};

int bthsEnumValue(const CBthsEnumName *names, const char *name) __asm__("FUN_08fbd900");
const char *bthsEnumName(const CBthsEnumName *names, int value) __asm__("FUN_08fbd94c");

extern const char *const bthsResultNames[] __asm__("d_09a5cb10");
extern const char *const bthsSelectNetworkNames[] __asm__("d_09a5cb00");
extern const char *const bthsPowerStateNames[] __asm__("d_09a5cad8");
extern const char *const bthsBtaModeNames[] __asm__("d_09a5cac4");
extern const CBthsEnumName bthsSmsMemoryNames[] __asm__("d_0996d9a4");
extern const CBthsEnumName bthsSmsStorageNames[] __asm__("d_0996d9c4");
extern const CBthsEnumName bthsRegisterStateNames[] __asm__("d_0996d9ec");
extern const CBthsEnumName bthsSmsStatusNames[] __asm__("d_0996dcac");
extern const CBthsEnumName bthsSmsBufferNames[] __asm__("d_0996dcdc");
extern const CBthsEnumName bthsUssdStateNames[] __asm__("d_0996db6c");
extern const CBthsEnumName bthsLockTypeNames[] __asm__("d_0996dc84");
extern const CBthsEnumName bthsBarringTypeNames[] __asm__("d_0996dc14");
extern const CBthsEnumName bthsLockModeNames[] __asm__("d_0996dc64");
extern const CBthsEnumName bthsServiceModeNames[] __asm__("d_0996dbac");
extern const CBthsEnumName bthsForwardReasonNames[] __asm__("d_0996dbdc");
extern const CBthsEnumName bthsPhonebookNames[] __asm__("d_0996da5c");
extern const CBthsEnumName bthsCallStateNames[] __asm__("d_0996dcfc");
extern const CBthsEnumName bthsCategoryNames[] __asm__("d_0996d924");
extern const CBthsEnumName bthsPhoneCategoryNames[] __asm__("d_0996db1c");
extern const CBthsEnumName bthsWindowMoveNames[] __asm__("d_0996daec");
extern const CBthsEnumName bthsSpellerModeNames[] __asm__("d_0996dacc");
extern const CBthsEnumName bthsTrustModeNames[] __asm__("d_0996da44");
extern const CBthsEnumName bthsPinStateNames[] __asm__("d_0996da24");

class CtemicGcfRef {
public:
    CtemicGcfRef();
    CtemicGcfRef(GCFStruct *gcf);
    virtual CtemicGcfRef *self();
    virtual CtemicGcfRef *copy(CtemicGcfRef *source) __asm__("FUN_08fd1574");
    virtual ~CtemicGcfRef();
    virtual GCFStruct *gcf();
    virtual GCFStruct *setGcf(GCFStruct *gcf);

private:
    GCFStruct *m_gcf;
};

enum EBthsSmsStatus {
    BTHS_SMS_RECEIVED_UNREAD,
    BTHS_SMS_RECEIVED_READ,
    BTHS_SMS_STORED_UNSENT,
    BTHS_SMS_STORED_SENT,
    BTHS_SMS_ALL = 5
};

enum EBthsPinState {
    BTHS_PIN_STATE_FIRST,
    BTHS_PIN_STATE_LAST = 7
};

enum EBthsCategory {
    BTHS_CATEGORY_UNKNOWN,
    BTHS_CATEGORY_OFFICE = 1,
    BTHS_CATEGORY_HOME = 2,
    BTHS_CATEGORY_MOBILE = 4,
    BTHS_CATEGORY_PREFERRED = 4096
};

typedef CHBList<int> CBthsIntList;
typedef CHBList<CHBList<int> > CBthsIntLists;
typedef CHBList<CHBString> CBthsStringList;
typedef CHBList<EBthsSmsStatus> SSmsStatusList;
typedef CHBList<EBthsPinState> CBthsPinStateList;
typedef CHBList<EBthsCategory> CBthsCategoryList;
typedef CHBList<CHBList<EBthsCategory> > SCategoryLists;
typedef CHBList<CtemicscpapiListener *> CBthsListenerList;

template <> int &CHBList<int>::operator[](int i) __asm__("FUN_0806baf8");
template <> const int &CHBList<int>::operator[](int i) const __asm__("FUN_080d3950");
template <> CHBList<int>::CHBList(const CHBList<int> &other);
template <> CHBList<int>::~CHBList();
template <> CHBString &CHBList<CHBString>::operator[](int i) __asm__("FUN_080643b4");
template <> const CHBString &CHBList<CHBString>::operator[](int i) const __asm__("FUN_0806c590");
template <> CHBList<CHBString>::CHBList(const CHBList<CHBString> &other);
template <> CHBList<CHBString>::~CHBList();
template <> const EBthsSmsStatus &CHBList<EBthsSmsStatus>::operator[](int i) const __asm__("FUN_08fcb830");
template <> EBthsPinState &CHBList<EBthsPinState>::operator[](int i) __asm__("FUN_08fcb190");
template <> CHBList<EBthsPinState>::CHBList(const CHBList<EBthsPinState> &other);
template <> CHBList<EBthsPinState>::~CHBList();
template <> const EBthsCategory &CHBList<EBthsCategory>::operator[](int i) const __asm__("FUN_08fcc88c");
template <> CHBList<EBthsCategory>::CHBList(const CHBList<EBthsCategory> &other);
template <> CHBList<EBthsCategory>::~CHBList();
template <> CHBList<EBthsCategory>::CHBList();
template <> void CHBList<EBthsCategory>::resize(int n, const EBthsCategory &fill) __asm__("FUN_0883ea24");
template <> void CHBList<EBthsCategory>::append(const EBthsCategory &value) __asm__("FUN_0883eb90");
template <> CHBList<int>  &CHBList<CHBList<int> >::operator[](int i) __asm__("FUN_08fcc4d0");
template <> CHBList<CHBList<int> >::CHBList(const CHBList<CHBList<int> > &other);
template <> CHBList<CHBList<int> >::~CHBList();
template <> const CHBList<EBthsCategory>  &CHBList<CHBList<EBthsCategory> >::operator[](int i) const
    __asm__("FUN_08fcb52c");
template <> CtemicscpapiListener *&CHBList<CtemicscpapiListener *>::operator[](int i) __asm__("FUN_08fcc0b4");
template <> void CHBList<CtemicscpapiListener *>::resize(int n, CtemicscpapiListener *const &fill)
    __asm__("FUN_08fccc2c");
template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::CHBList(int capacity);
template <> CHBList<CHBString> &CHBList<CHBString>::operator=(const CHBList<CHBString> &other) __asm__("FUN_080b1208");
template <> void CHBList<CHBString>::append(const CHBString &value) __asm__("FUN_08064d54");
template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int> &CHBList<int>::operator=(const CHBList<int> &other) __asm__("FUN_080d6bd4");
template <> void CHBList<int>::append(const int &value) __asm__("FUN_0806bec8");
template <> CHBList<CHBList<EBthsCategory> >::CHBList(int capacity);
template <> CHBList<CHBList<EBthsCategory> > &CHBList<CHBList<EBthsCategory> >::
    operator=(const CHBList<CHBList<EBthsCategory> > &other) __asm__("FUN_08fccd7c");
template <> void CHBList<CHBList<EBthsCategory> >::append(const CHBList<EBthsCategory>  &value) __asm__("FUN_0883f0a4");
template <> CHBList<CHBList<EBthsCategory> >::~CHBList();
template <> void CHBList<int>::resize(int n, const int &fill) __asm__("FUN_0814b1e0");
template <> void CHBList<CHBString>::clear() __asm__("FUN_0806e1c4");

template <class T> inline T listValue(const CHBList<T> &list, int i)
{
    return list[i];
}

template <class T> inline T listValue(CHBList<T> &list, int i)
{
    return list[i];
}

struct SApiVersion {
    SApiVersion();
    SApiVersion(const SApiVersion &other);
    ~SApiVersion();

    int protocol;
    CHBString systemName;
    CHBString hardwareNumber;
    CHBString hardwareVersion;
    CHBString softwareNumber;
    CHBString softwareVersion;
    CHBString serialNumber;
    CHBString sparePartNumber;
    CHBString info;
    CBthsIntList moduleIds;
    CBthsStringList moduleNames;
    CBthsIntList applicationVersions;
};

struct SApiCall {
    int id;
    int state;
    int type;
    int numberType;
    const char *number;
    const char *name;
    int conference;
    int duration;
    int missed;
};

struct SApiOperator {
    int state;
    const char *name;
    const char *shortName;
    const char *code;
};

struct SApiServiceState {
    int state;
    int service;
};

struct SApiFacilityLock {
    int mode;
    int type;
    int service;
};

struct SApiCallForward {
    int state;
    int reason;
    int service;
    CHBString number;
    int type;
    int time;
};

struct SApiSmsStorage {
    int storage;
    int memId;
    int used;
    int total;
};


struct SApiSms {
    SApiSms();
    ~SApiSms();

    CHBString text;
    CHBString serviceCenter;
    CHBString name;
    CHBString number;
    CHBString timestamp;
    int timezone;
    int status;
};

struct SApiPbkEntry {
    int index;
    CHBString number;
    int numberType;
    int category;
    CHBString name;
    int entryId;
    CHBString timestamp;
};

struct SApiPbkCallEntry {
    int index;
    CHBString number;
    int numberType;
    int category;
    CHBString name;
    int entryId;
    CHBString timestamp;
    int entryType;
    int motherId;
};

struct SApiPbkEdit {
    int book;
    int identifier;
    int index;
    int entryId;
    int numberType;
    char *number;
    char *name;
    int category;
    int newEntryId;
    int newNumberType;
    char *newNumber;
    char *newName;
    int newCategory;
};

struct SApiPbkCreate {
    int book;
    int identifier;
    int numberType;
    char *number;
    char *name;
    int category;
};

struct SApiAddressBookEntry {
    SApiAddressBookEntry();
    SApiAddressBookEntry(const SApiAddressBookEntry &other);
    ~SApiAddressBookEntry();

    int entryId;
    int hash;
    int storage;
    CHBString lastName;
    CHBString firstName;
    int count;
    CBthsStringList numbers;
    CBthsIntList types;
    SCategoryLists categories;
};

class BTHSAPI_CB_IF : public CtemicscpapiListener {
public:
    virtual int onEventBthsAbort(CtemicGcfRef *ref);
    virtual void slot4();
    virtual int onEventBthsAvailable(int available);
    virtual void slot6();
    virtual int onEventBthsAvailable(int available, const char *version);
    virtual void slot8();
    virtual void slot9();
    virtual int onPing(int value, CtemicGcfRef *ref);
    virtual int onPhoneEnable(int type, const CHBString &code, const CHBString &newCode, CtemicGcfRef *ref);
    virtual int onDialNumber(const CHBString &number, CtemicGcfRef *ref);
    virtual int onDialNumber(const CHBString &number, const CHBString &name, CtemicGcfRef *ref);
    virtual int onEmergency(CtemicGcfRef *ref);
    virtual int onHangupCall(unsigned char callId, CtemicGcfRef *ref);
    virtual void slot16();
    virtual int onAcceptCall(CtemicGcfRef *ref);
    virtual int onSendDTMF(const CHBString &sequence, CtemicGcfRef *ref);
    virtual int onMicMuteOnOff(int mode, CtemicGcfRef *ref);
    virtual int onSwitchOn(CtemicGcfRef *ref);
    virtual int onSwitchOff(CtemicGcfRef *ref);
    virtual int onReadIMEI(CtemicGcfRef *ref);
    virtual int onReadIMSI(CtemicGcfRef *ref);
    virtual int onReadSIMID(CtemicGcfRef *ref);
    virtual int onSelectNetworkOperator(int manual, const CHBString &code, CtemicGcfRef *ref);
    virtual int onGetPinCount(CtemicGcfRef *ref);
    virtual int onSetSimState(int state, CtemicGcfRef *ref);
    virtual int onReadOperatorList(int maxCount, CtemicGcfRef *ref);
    virtual int onGetStates(CtemicGcfRef *ref);
    virtual int onGetMissedCalls(int reset, CtemicGcfRef *ref);
    virtual void slot31();
    virtual void slot32();
    virtual int onSWDLGetFile(CtemicGcfRef *ref);
    virtual int onSWDLReadFile(int size, CtemicGcfRef *ref);
    virtual int onVolumeReport(int volume, CtemicGcfRef *ref);
    virtual int onSignalQuality(CtemicGcfRef *ref);
    virtual int onRegisterState(CtemicGcfRef *ref);
    virtual int onGetCallList(CtemicGcfRef *ref);
    virtual int onGetHandsFree(CtemicGcfRef *ref);
    virtual int onLockState(CtemicGcfRef *ref);
    virtual int onGetNetworkOperator(CtemicGcfRef *ref);
    virtual int onHandsFreeOnOff(int mode, CtemicGcfRef *ref);
    virtual int onGetPowerState(CtemicGcfRef *ref);
    virtual int onSetCradleState(int state, CtemicGcfRef *ref);
    virtual int onMPYRelease(CtemicGcfRef *ref);
    virtual int onMemoryDial(int index, CtemicGcfRef *ref);
    virtual int onResume(CtemicGcfRef *ref);
    virtual int onHold(CtemicGcfRef *ref);
    virtual int onMPYSwap(CtemicGcfRef *ref);
    virtual int onMPYReplace(CtemicGcfRef *ref);
    virtual int onMPYConference(CtemicGcfRef *ref);
    virtual int onGetSmsc(CtemicGcfRef *ref);
    virtual int onSetSmsc(const char *number, int type, CtemicGcfRef *ref);
    virtual int onGetSmsSettings(CtemicGcfRef *ref);
    virtual int onSetSmsSettings(int period, int report, int store, CtemicGcfRef *ref);
    virtual int onSMSReadDetails(int index, int markRead, int storage, CtemicGcfRef *ref);
    virtual int onSMSReadDetailsByStatus(int status, int markRead, int storage, CtemicGcfRef *ref);
    virtual int onSMSReadStorages(CtemicGcfRef *ref);
    virtual int onSMSDelete(int index, int storage, CtemicGcfRef *ref);
    virtual int onSMSDeleteByStatus(int status, int storage, CtemicGcfRef *ref);
    virtual void slot61();
    virtual void slot62();
    virtual int onSMSSend(const SApiSms &sms, CtemicGcfRef *ref);
    virtual int onSMSSend(const CHBString &pdu, CtemicGcfRef *ref);
    virtual int onSMSSend(int index, CtemicGcfRef *ref);
    virtual int onSMSStore(const CHBString &pdu, int status, CtemicGcfRef *ref);
    virtual int onSMSChangeState(int index, int storage, int status, CtemicGcfRef *ref);
    virtual int onCLIR(int mode, CtemicGcfRef *ref);
    virtual int onChangeUnlockCode(int type, const char *newCode, const char *code, CtemicGcfRef *ref);
    virtual int onCallBarring(int type, int mode, const char *password, int service, CtemicGcfRef *ref);
    virtual int onCallForward(int reason, int mode, const char *number, int type, int service, int time,
                              CtemicGcfRef *ref);
    virtual int onCallForward(int reason, int service, CtemicGcfRef *ref);
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual int onPbkIndentification(int book, int editable, CtemicGcfRef *ref);
    virtual int onPbkReadProperty(int book, CtemicGcfRef *ref);
    virtual int onPbkReadEntry(int book, int first, int last, CtemicGcfRef *ref);
    virtual int onPbkEditEntry(const SApiPbkEdit *entry, CtemicGcfRef *ref);
    virtual int onPbkCreateEntry(const SApiPbkCreate *entry, CtemicGcfRef *ref);
    virtual int onPbkDeleteEntry(int book, int identifier, int index, CtemicGcfRef *ref);
    virtual int onPbkDelete(int book, int identifier, CtemicGcfRef *ref);
    virtual void slot83();
    virtual void onRespAudio(int error, int userData);
    virtual void onRespVersion(SApiVersion version, int error, int userData);
    virtual void onEventVersion(SApiVersion version);
    virtual void slot87();
    virtual void slot88();
    virtual int onAddressBookView(int mode, int viewType, const CHBString &filter, int windowSize, CtemicGcfRef *ref);
    virtual int onAddressBookWindow(int entryId, int move, CtemicGcfRef *ref);
    virtual int onAddressBookReadDetails(int entryId, CtemicGcfRef *ref);
    virtual int onAddressBookSearchSpeller(int mode, const CHBString &text, CtemicGcfRef *ref);
    virtual int onAddressBookResolve(CBthsStringList numbers, CtemicGcfRef *ref);
    virtual int onAddressBookCreateEntry(SApiAddressBookEntry entry, CtemicGcfRef *ref);
    virtual int onAddressBookModifyEntry(SApiAddressBookEntry entry, CtemicGcfRef *ref);
    virtual int onAddressBookDeleteEntry(int entryId, int hash, CtemicGcfRef *ref);
    virtual void slot97();
    virtual int onAddressBookSetProfile(int profile, const CHBString &password, CtemicGcfRef *ref);
    virtual int onAddressBookTrustProfile(int mode, CtemicGcfRef *ref);
};

class CtemicBthsApi : public Ctemicscpapi {
public:
    CtemicBthsApi(const char *threadName, const char *connection, const char *service);
    virtual ~CtemicBthsApi();
    virtual void processEvent(CtemicscpEvent *event);
    virtual char **ctrlStrings();
    virtual const char *name();
    virtual void mapGCFMessageToApi(CtemicscpapiListener *listener, const CHBString &name, GCFStruct *gcf,
                                    CtemicscpCallback *callback);
    virtual const char *apiName() __asm__("FUN_08fbdcbe");
    virtual int sendHuVersion(const char *version) __asm__("FUN_08fbef14");
    virtual int respPing(int value, int result, CtemicGcfRef *ref) __asm__("FUN_08fbf664");
    virtual int respGetStates(int result, CtemicGcfRef *ref) __asm__("FUN_08fbfb24");
    virtual int respPhoneEnable(int result, CtemicGcfRef *ref) __asm__("FUN_08fc1da8");
    virtual int respSwitchOn(int result, CtemicGcfRef *ref) __asm__("FUN_08fbfc0c");
    virtual int respSwitchOff(int result, CtemicGcfRef *ref) __asm__("FUN_08fbfcf4");
    virtual int respVolumeReport(int result, CtemicGcfRef *ref) __asm__("FUN_08fbfe0c");
    virtual int respReadIMEI(const char *imei, int result, CtemicGcfRef *ref) __asm__("FUN_08fbfef4");
    virtual int eventIMEI(const char *imei) __asm__("FUN_08fbd4bc");
    virtual int respReadIMSI(const char *imsi, int result, CtemicGcfRef *ref) __asm__("FUN_08fc026c");
    virtual int eventIMSI(const char *imsi) __asm__("FUN_08fbd4d6");
    virtual int respReadSIMID(const char *simId, int result, CtemicGcfRef *ref) __asm__("FUN_08fc00b8");
    virtual int eventSIMID(const char *simId) __asm__("FUN_08fbd4f0");
    virtual int respSelectNetworkOperator(int result, CtemicGcfRef *ref) __asm__("FUN_08fc04d8");
    virtual int respDialNumber(int callId, int result, CtemicGcfRef *ref) __asm__("FUN_08fc0938");
    virtual int respEmergency(int callId, int result, CtemicGcfRef *ref) __asm__("FUN_08fc0af8");
    virtual int respHangupCall(int result, CtemicGcfRef *ref) __asm__("FUN_08fc20d4");
    virtual int respLockState(int state, int result, CtemicGcfRef *ref) __asm__("FUN_08fbf368");
    virtual int respGetPinCount(int count, int result, CtemicGcfRef *ref) __asm__("FUN_08fc1dfc");
    virtual int respSetSimState(int result, CtemicGcfRef *ref) __asm__("FUN_08fc1fd8");
    virtual int respAcceptCall(int result, CtemicGcfRef *ref) __asm__("FUN_08fc1060");
    virtual int respSignalQuality(int quality, int ber, int result, CtemicGcfRef *ref) __asm__("FUN_08fc2128");
    virtual int respRegisterState(int state, int result, CtemicGcfRef *ref) __asm__("FUN_08fc2214");
    virtual int respSendDTMF(int result, CtemicGcfRef *ref) __asm__("FUN_08fc235c");
    virtual int respGetCallList(const SApiCall *calls, unsigned count, int result,
                                CtemicGcfRef *ref) __asm__("FUN_08fc131c");
    virtual int eventCallList(const SApiCall *calls, int count) __asm__("FUN_08fbd50a");
    virtual int respHandsFreeOnOff(int result, CtemicGcfRef *ref) __asm__("FUN_08fc202c");
    virtual int respMicMuteOnOff(int result, CtemicGcfRef *ref) __asm__("FUN_08fc2080");
    virtual int respGetHandsFree(int mode, int result, CtemicGcfRef *ref) __asm__("FUN_08fc23b0");
    virtual int respSetCradleState(int result, CtemicGcfRef *ref) __asm__("FUN_08fc25e4");
    virtual int respGetPowerState(int state, int btaMode, int modemReady, int result,
                                  CtemicGcfRef *ref) __asm__("FUN_08fc24a8");
    virtual int respMPYRelease(int result, CtemicGcfRef *ref) __asm__("FUN_08fc2754");
    virtual int respGetNetworkOperator(const char *code, const char *name, const char *shortName, int mode, int result,
                                       CtemicGcfRef *ref) __asm__("FUN_08fc2638");
    virtual int respMemoryDial(int callId, int result, CtemicGcfRef *ref) __asm__("FUN_08fc28a4");
    virtual int respResume(int result, CtemicGcfRef *ref) __asm__("FUN_08fc297c");
    virtual int respHold(int result, CtemicGcfRef *ref) __asm__("FUN_08fc29d0");
    virtual int respMPYSwap(int result, CtemicGcfRef *ref) __asm__("FUN_08fc27a8");
    virtual int respMPYReplace(int result, CtemicGcfRef *ref) __asm__("FUN_08fc27fc");
    virtual int respMPYConference(int result, CtemicGcfRef *ref) __asm__("FUN_08fc2850");
    virtual int respReadOperatorList(const SApiOperator *list, unsigned count, int result,
                                     CtemicGcfRef *ref) __asm__("FUN_08fc05f4");
    virtual int respSmsReadStorages(unsigned count, const SApiSmsStorage *list, int result,
                                    CtemicGcfRef *ref) __asm__("FUN_08fc31dc");
    virtual void slot53() __asm__("FUN_08fbd528");
    virtual int eventSmsStorage(const SApiSmsStorage &storage) __asm__("FUN_08fca420");
    virtual int respMissedCallsReset(int reset, int count, int result, CtemicGcfRef *ref) __asm__("FUN_08fc1c90");
    virtual int eventHandsFreeMode(int mode) __asm__("FUN_08fc9368");
    virtual int eventMicMuteState(int state) __asm__("FUN_08fc9450");
    virtual int eventRegisterState(int state) __asm__("FUN_08fc9538");
    virtual int eventLockState(int state) __asm__("FUN_08fc9628");
    virtual int eventPinCount(int count) __asm__("FUN_08fc97c8");
    virtual int eventSignalQuality(int quality, int ber) __asm__("FUN_08fc9888");
    virtual int eventPowerState(int state, int btaMode, int modemReady) __asm__("FUN_08fc9960");
    virtual int eventNetworkOperator(const char *code, const char *name, const char *shortName,
                                     int mode) __asm__("FUN_08fc9a90");
    virtual int eventMissedCalls(int count) __asm__("FUN_08fc9ba4");
    virtual void onGetLocateHandset(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc9c64");
    virtual int eventLocateHandset(int on) __asm__("FUN_08fc9e2c");
    virtual int respGetLocateHandset(int reset, int result, CtemicGcfRef *ref) __asm__("FUN_08fc9d28");
    virtual int eventDimming(int pcmSensor, int combiSensor, int sunSensor, int pwm) __asm__("FUN_08fc9efc");
    virtual void onGetSourceSelection(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc9ffc");
    virtual int respGetSourceSelection(int source, int result, CtemicGcfRef *ref) __asm__("FUN_08fca07c");
    virtual int eventSourceSelection(int source) __asm__("FUN_08fca1e0");
    virtual int respSmsFolder(int result, CtemicGcfRef *ref) __asm__("FUN_08fc3514");
    virtual int respSmsRead(int storage, unsigned count, const int *indexList, const SApiSms *messages, int result,
                            CtemicGcfRef *ref) __asm__("FUN_08fc2a24");
    virtual int respSmsReadList(int storage, unsigned count, const CBthsIntList &indices, const CBthsStringList &texts,
                                const SSmsStatusList &states, int result, CtemicGcfRef *ref) __asm__("FUN_08fcbeac");
    virtual int respSmsReadList(int storage, unsigned count, const CBthsIntList &indices, const CBthsStringList &texts,
                                const CBthsStringList &names, const SSmsStatusList &states, int result,
                                CtemicGcfRef *ref) __asm__("FUN_08fcbc7c");
    virtual int eventSmsReceived(int index, int storage) __asm__("FUN_08fca334");
    virtual int eventSmsPush(int storage, unsigned count, const int *indexList,
                             const SApiSms *messages) __asm__("FUN_08fc2e80");
    virtual int eventSmsDeleted(int storage, unsigned count, const CBthsIntList &indices) __asm__("FUN_08fcad48");
    virtual int eventSmsPush(int storage, unsigned count, const CBthsIntList &indices, const CBthsStringList &texts,
                             const SSmsStatusList &states) __asm__("FUN_08fcba90");
    virtual int eventSmsChanged(int storage, unsigned count, const CBthsIntList &indices, const CBthsStringList &texts,
                                const CBthsStringList &names, const SSmsStatusList &states) __asm__("FUN_08fcb864");
    virtual void slot81() __asm__("FUN_08fc42b8");
    virtual void slot82() __asm__("FUN_08fc4440");
    virtual int respSmsSend(int index, int result, CtemicGcfRef *ref) __asm__("FUN_08fc4624");
    virtual int respSmsGetBufferState(int state, int result, CtemicGcfRef *ref) __asm__("FUN_08fc374c");
    virtual int eventSmsBufferState(int state) __asm__("FUN_08fbd59c");
    virtual int respGetSmsc(const CHBString &number, int type, int result, CtemicGcfRef *ref) __asm__("FUN_08fc391c");
    virtual int eventSmsc(const CHBString &number, int type) __asm__("FUN_08fbd548");
    virtual int respSmsDelete(int result, CtemicGcfRef *ref) __asm__("FUN_08fc3b4c");
    virtual int eventSmsSettings(int period, int report, int store) __asm__("FUN_08fbd5b8");
    virtual int respGetSmsSettings(int period, int report, int store, int result,
                                   CtemicGcfRef *ref) __asm__("FUN_08fc3c38");
    virtual int respSmsStatus(int result, CtemicGcfRef *ref) __asm__("FUN_08fc3e8c");
    virtual int respSmsChangeState(int result, CtemicGcfRef *ref) __asm__("FUN_08fc402c");
    virtual int respServiceCode(int result, CtemicGcfRef *ref) __asm__("FUN_08fc0a10");
    virtual int respChangeUnlockCode(int result, CtemicGcfRef *ref) __asm__("FUN_08fc47fc");
    virtual int respFacilityLock(const SApiFacilityLock *locks, unsigned count, int result,
                                 CtemicGcfRef *ref) __asm__("FUN_08fc4990");
    virtual int eventFacilityLock(const SApiFacilityLock *locks, int count) __asm__("FUN_08fbd5dc");
    virtual int respCallForward(const SApiCallForward *list, unsigned count, int result,
                                CtemicGcfRef *ref) __asm__("FUN_08fc4d68");
    virtual int eventCallForward(const SApiCallForward *list, int count) __asm__("FUN_08fbd5fc");
    virtual int respCallWaitingState(const SApiServiceState *states, unsigned count, int result,
                                     CtemicGcfRef *ref) __asm__("FUN_08fc5434");
    virtual int respCallWaiting(int result, CtemicGcfRef *ref) __asm__("FUN_08fc55b4");
    virtual int eventCallWaiting(const SApiServiceState *states, int count) __asm__("FUN_08fbd61c");
    virtual int eventServiceData(int state, const CHBString &text) __asm__("FUN_08fc5608");
    virtual int respCLIR(int service, int mode, int result, CtemicGcfRef *ref) __asm__("FUN_08fc5168");
    virtual int eventCLIR(int state, int networkState) __asm__("FUN_08fbd63c");
    virtual int respPbkGetBooks(const int *books, int count, int result, CtemicGcfRef *ref) __asm__("FUN_08fc57a4");
    virtual void slot106() __asm__("FUN_08fc59e0");
    virtual int respPbkIndentification(int book, int identifier, int editable, int result,
                                       CtemicGcfRef *ref) __asm__("FUN_08fc5b34");
    virtual void slot108() __asm__("FUN_08fbd65c");
    virtual int respPbkReadProperty(int book, int identifier, int editable, int used, int total, int result,
                                    CtemicGcfRef *ref) __asm__("FUN_08fc5d6c");
    virtual void slot110() __asm__("FUN_08fbd680");
    virtual int respPbkReadProperty(int book, int identifier, int editable, int used, int total, int nameLength,
                                    int numberLength, int result, CtemicGcfRef *ref) __asm__("FUN_08fc5ed0");
    virtual void slot112() __asm__("FUN_08fbd6ac");
    virtual int respPbkReadEntry(int book, int identifier, const SApiPbkCallEntry *entries, unsigned count, int result,
                                 CtemicGcfRef *ref) __asm__("FUN_08fc6174");
    virtual void slot114() __asm__("FUN_08fbd6e0");
    virtual int respPbkReadEntry(int book, int identifier, const SApiPbkEntry *entries, unsigned count, int result,
                                 CtemicGcfRef *ref) __asm__("FUN_08fc64f0");
    virtual void slot116() __asm__("FUN_08fbd708");
    virtual void slot117() __asm__("FUN_08fc6c28");
    virtual void slot118() __asm__("FUN_08fbd730");
    virtual void slot119() __asm__("FUN_08fc6d64");
    virtual void slot120() __asm__("FUN_08fbd754");
    virtual void slot121() __asm__("FUN_08fbd778");
    virtual void slot122() __asm__("FUN_08fc7014");
    virtual void slot123() __asm__("FUN_08fbd79c");
    virtual void slot124() __asm__("FUN_08fc7150");
    virtual void slot125() __asm__("FUN_08fbd7c0");
    virtual void slot126() __asm__("FUN_08fbd7e4");
    virtual void slot127() __asm__("FUN_08fc73ac");
    virtual void slot128() __asm__("FUN_08fbd808");
    virtual int respPbkDeleteEntry(int book, int identifier, int type, int result,
                                   CtemicGcfRef *ref) __asm__("FUN_08fc74e8");
    virtual void slot130() __asm__("FUN_08fbd82c");
    virtual void slot131() __asm__("FUN_08fbd850");
    virtual int respPbkDelete(int book, int identifier, int result, CtemicGcfRef *ref) __asm__("FUN_08fc7724");
    virtual void slot133() __asm__("FUN_08fbd874");
    virtual void slot134() __asm__("FUN_08fbd894");
    virtual void slot135() __asm__("FUN_08fc79f8");
    virtual void slot136() __asm__("FUN_08fbd8b6");
    virtual void slot137() __asm__("FUN_08fbd8da");
    virtual int reqAudio(int on, CtemicscpCallback *callback) __asm__("FUN_08fc9088");
    virtual int reqVersion(CtemicscpCallback *callback) __asm__("FUN_08fc9258");
    virtual int respAddressBookRead(int result, CtemicGcfRef *ref) __asm__("FUN_08fc7c88");
    virtual int respAddressBookView(int entryId, int hash, int book, CHBString firstName, CHBString lastName,
                                    int result, CtemicGcfRef *ref) __asm__("FUN_08fc7d20");
    virtual int respAddressBookView(int entryId, int book, CHBString info, int result,
                                    CtemicGcfRef *ref) __asm__("FUN_08fc7e94");
    virtual int respAddressBookReadNext(int result, CtemicGcfRef *ref) __asm__("FUN_08fc80d8");
    virtual int respAddressBookRemove(int result, CtemicGcfRef *ref) __asm__("FUN_08fc8238");
    virtual int respAddressBookReadDetails(int id, int crc, int storage, CHBString firstName, CHBString lastName,
                                           int count, const CBthsStringList &numbers, const CBthsIntList &types,
                                           const SCategoryLists &categories, int result,
                                           CtemicGcfRef *ref) __asm__("FUN_08fcb564");
    virtual int respAddressBookSearchSpeller(const char *name, int result, CtemicGcfRef *ref) __asm__("FUN_08fc83e8");
    virtual void slot147() __asm__("FUN_08fc85b0");
    virtual int respAddressBookCreateEntry(int entry, int result, CtemicGcfRef *ref) __asm__("FUN_08fc8648");
    virtual int respAddressBookUpdateEntry(int result, CtemicGcfRef *ref) __asm__("FUN_08fc8720");
    virtual int respAddressBookGetProfiles(int result, CtemicGcfRef *ref) __asm__("FUN_08fc8b60");
    virtual int respAddressBookProfiles(int result, CtemicGcfRef *ref, CBthsIntList ids, CBthsStringList imeis,
                                        CBthsStringList imsis, CBthsStringList names, CBthsIntList homes,
                                        CBthsIntList sizes, CBthsIntLists trustedIds, int used, int storages,
                                        int maxEntries) __asm__("FUN_08fcc508");
    virtual int respAddressBookProfiles(int result, CtemicGcfRef *ref, CBthsIntList ids, CBthsStringList imeis,
                                        CBthsStringList imsis, CBthsStringList names, CBthsIntList homes,
                                        CBthsIntList sizes, CBthsPinStateList pinStates, int used, int storages,
                                        int maxEntries) __asm__("FUN_08fcb1c4");
    virtual int respAddressBookSetProfile(int result, CtemicGcfRef *ref) __asm__("FUN_08fc88c0");
    virtual int respAddressBookTrustProfile(int result, CtemicGcfRef *ref) __asm__("FUN_08fc8a30");
    virtual int respAddressBookResolve(int count, const CBthsStringList &numbers, const CBthsStringList &names,
                                       int result, CtemicGcfRef *ref) __asm__("FUN_08fcafc8");
    virtual int eventAddressBookEntryId(int id, int crc) __asm__("FUN_08fc8c18");
    virtual int eventAddressBookName(int id, int crc, int storage, const CHBString &firstName,
                                     const CHBString &lastName) __asm__("FUN_08fc8cb8");
    virtual int eventAddressBookOverview(int id, int storage, const CHBString &name) __asm__("FUN_08fc8d54");
    virtual int eventAddressBookEntry(int id, int crc, int storage, const CHBString &firstName,
                                      const CHBString &lastName, int count, const CBthsStringList &numbers,
                                      const CBthsIntList &types,
                                      const SCategoryLists &categories) __asm__("FUN_08fc8ddc");
    virtual int eventAddressBookProfiles(CBthsIntList ids, CBthsStringList imeis, CBthsStringList imsis,
                                         CBthsStringList names, CBthsIntList homes, CBthsIntList sizes,
                                         CBthsIntLists trustedIds, int storages,
                                         int maxEntries) __asm__("FUN_08fcca5c");
    virtual int eventAddressBookProfiles(CBthsIntList ids, CBthsStringList imeis, CBthsStringList imsis,
                                         CBthsStringList names, CBthsIntList homes, CBthsIntList sizes,
                                         CBthsPinStateList pinStates, int storages,
                                         int maxEntries) __asm__("FUN_08fcc3a0");
    virtual void slot162() __asm__("FUN_08fc8e8c");
    virtual int eventAddressBookAccess(int state) __asm__("FUN_08fc8fc8");
    virtual int eventAddressBookChanged(int profile, int flag) __asm__("FUN_08fc8edc");
    virtual int eventSWDLFileReady(int file, int ready, CtemicGcfRef *ref) __asm__("FUN_08fca7ec");
    virtual int respSWDLReadFile(const unsigned char *data, unsigned count, int result,
                                 CtemicGcfRef *ref) __asm__("FUN_08fcabc4");
    virtual void slot167() __asm__("FUN_08fca6ac");
    virtual int eventEmergencyNumbers(CBthsStringList numbers) __asm__("FUN_08fcaea8");
    virtual int eventLanguage(const CHBString &language) __asm__("FUN_08fca540");
    virtual int eventInterfaceVersion(const CHBString &version) __asm__("FUN_08fca600");
    virtual int eventDevicePowerOff() __asm__("FUN_08fca61c");
    virtual int sendGetRegisterCall() __asm__("FUN_08fbee5c");
    virtual int appendPbkEntry(GCFStruct *gcf, int book, int identifier,
                               const SApiPbkCallEntry *entry) __asm__("FUN_08fc6808");
    virtual int appendPbkEntry(GCFStruct *gcf, int book, int identifier,
                               const SApiPbkEntry *entry) __asm__("FUN_08fc6910");
    virtual int getErrorCode(GCFStruct *gcf) __asm__("FUN_08fbed64");
    virtual int getCallid(int *callId, GCFStruct *gcf) __asm__("FUN_08fbeb2c");
    virtual GCFStruct *getGCFfromObj(CtemicGcfRef *ref) __asm__("FUN_08fbebd8");
    virtual int sendGCF(GCFStruct **gcf) __asm__("FUN_08fbec4c");
    virtual int freeGCF(GCFStruct **gcf) __asm__("FUN_08fbecf0");
    virtual int getIntValue(GCFStruct *gcf, const char *name, int *value) __asm__("FUN_08fbee28");
    virtual int sendResultResp(int result, GCFStruct **gcf) __asm__("FUN_08fbefd8");
    virtual int sendResultResp(int result, CtemicGcfRef *ref) __asm__("FUN_08fbf0fc");
    virtual void onRespBthsAvailable(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf73c");
    virtual void onEventBthsAvailable(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf858");
    virtual void onPing(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf59c");
    virtual void onGetStates(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbfa90");
    virtual void onSwitchON(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbfb78");
    virtual void onSwitchOFF(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbfc60");
    virtual void onSelectNetworkOperator(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc038c");
    virtual void onReadIMEI(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbfe60");
    virtual void onReadIMSI(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc01d8");
    virtual void onReadSIMID(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0024");
    virtual void onDialNumber(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc07e8");
    virtual void onEmergency(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0a64");
    virtual void onHangupCall(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0f18");
    virtual void onAcceptCall(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0fe0");
    virtual void onHandsFreeOnOff(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0cf4");
    virtual void onMicMuteOnOff(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0e10");
    virtual void onSendDTMF(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc11b4");
    virtual void onPhoneEnable(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf1c4");
    virtual void onSetCradleState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc0bd0");
    virtual void onGetMissedCalls(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1bcc");
    virtual void onLockState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf2e8");
    virtual void onGetPinCount(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf51c");
    virtual void onSetSimState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1ed4");
    virtual void onRegisterState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1134");
    virtual void onSignalQuality(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc10b4");
    virtual void onGetCallList(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc129c");
    virtual void onGetHandsFree(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc166c");
    virtual void onGetNetworkOperator(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc176c");
    virtual void onReadOperatorList(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc052c");
    virtual void onGetPowerState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc16ec");
    virtual void onMPYRelease(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc17ec");
    virtual void onVolumeReport(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbfd48");
    virtual void onMemoryDial(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc19f8");
    virtual void onHold(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1b48");
    virtual void onResume(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1ac4");
    virtual void onMPYSwap(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc186c");
    virtual void onMPYReplace(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc18f0");
    virtual void onMPYConference(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc1974");
    virtual void onSMSReadStorages(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3144");
    virtual void onSMSDelete(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc338c");
    virtual void onSMSReadDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3568");
    virtual void onSMSShowDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc2cd4");
    virtual void onSMSSend(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc40d8");
    virtual void onSMSSendIndex(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc4374");
    virtual void onSMSStore(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc44fc");
    virtual void onSMSChangeState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3ee0");
    virtual void onGetSmsc(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3884");
    virtual void onSetSmsc(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3a5c");
    virtual void onGetSmsSettings(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3ba0");
    virtual void onSetSmsSettings(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3d84");
    virtual void onCLIR(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc4fac");
    virtual void onGetCLIR(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc50bc");
    virtual void onChangeUnlockCode(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc46e0");
    virtual void onCallBarring(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc4850");
    virtual void onCallForward(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc4b68");
    virtual void onCallWaiting(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc5334");
    virtual void onPbkGetBooks(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc570c");
    virtual void onPbkLock(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc58e0");
    virtual void onPbkReadProperty(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc5c90");
    virtual void onPbkIndentification(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc5a34");
    virtual void onPbkReadEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc6054");
    virtual void onPbkEditEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc6a04");
    virtual void onPbkCreateEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc6ea0");
    virtual void onPbkDeleteEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc728c");
    virtual void onPbkDelete(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc7624");
    virtual void onPbkMoveEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc7884");
    virtual void onRespAudio(BTHSAPI_CB_IF *callback, GCFStruct *gcf, int userData) __asm__("FUN_08fc91c4");
    virtual void onRespVersion(BTHSAPI_CB_IF *callback, GCFStruct *gcf, int userData) __asm__("FUN_08fcc2b8");
    virtual void onEventVersion(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fcc1f4");
    virtual int getVersion(SApiVersion &version, GCFStruct *gcf) __asm__("FUN_08fcd0c8");
    virtual void onEventSWDLFinished(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf974");
    virtual void onEventSWDLProgress(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fbf9c4");
    virtual void onSMSBufferState(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc3704");
    virtual void onAddressBookProfile(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc8ac8");
    virtual void onAddressBookSetProfile(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc87b8");
    virtual void onAddressBookTrustProfile(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc8958");
    virtual void onAddressBookView(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc7b34");
    virtual void onAddressBookWindow(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc7fdc");
    virtual void onAddressBookReadDetails(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc8170");
    virtual void onAddressBookDeleteEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc84cc");
    virtual void onAddressBookResolve(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fcced8");
    virtual void onAddressBookSearchSpeller(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fc82d0");
    virtual void onAddressBookCreateEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fcd9cc");
    virtual void onAddressBookModifyEntry(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fcd4e8");
    virtual void onSWDLGetFile(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fca76c");
    virtual void onSWDLReadFile(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fca918");
    virtual void onEventBthsAbort(BTHSAPI_CB_IF *callback, GCFStruct *gcf) __asm__("FUN_08fca8c4");
    virtual GCFFV *createCategoryList(CBthsCategoryList values) __asm__("FUN_08fcc8c0");
    virtual GCFFV *createIntList(CBthsIntList values) __asm__("FUN_08fcacd4");
    virtual CBthsCategoryList parseCategoryList(GCFFV *list, int max) __asm__("FUN_08fcce30");
    void formatHex(char *text, const unsigned char *data, unsigned count) __asm__("FUN_08fcab78");
    void startConnecting(const char *connection, CBthsListenerList &listeners) __asm__("FUN_08fccc98");
    GCFStruct *createEvent(const char *service, const char *name) __asm__("FUN_08fbdcd4");

    CHBString m_connection;
    CHBString m_service;
    char **m_registrationMsgs;
};

#endif
