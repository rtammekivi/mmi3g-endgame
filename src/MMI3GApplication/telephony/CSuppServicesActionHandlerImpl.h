#ifndef CSUPPSERVICESACTIONHANDLERIMPL_H
#define CSUPPSERVICESACTIONHANDLERIMPL_H

#include "CHBString.h"
#include "CHBTrace.h"
#include "CTelList.h"

enum TelSuppServiceStatus { SUPPSERVICE_STATUS_UNDEFINED };
enum TelBearer { BEARER_UNDEFINED };
enum TelCLIRMode { CLIR_UNDEFINED };
enum TelCallBarringType { BARRING_UNDEFINED };
enum TelCallForwardReason { FORWARD_UNDEFINED };

enum TelSuppServiceType {
    SSTYPE_NONE = 0,
    SSTYPE_USSD_REQUEST = 3,
    SSTYPE_USSD_RESPONSE = 4,
    SSTYPE_CLIR = 10,
    SSTYPE_CALL_WAITING = 11,
    SSTYPE_CALL_FORWARD_UNCONDITIONAL = 14,
    SSTYPE_CALL_FORWARD_BUSY = 15,
    SSTYPE_CALL_FORWARD_NO_REPLY = 16,
    SSTYPE_CALL_FORWARD_NOT_REACHABLE = 17,
    SSTYPE_CALL_FORWARD_ALL = 18,
    SSTYPE_CALL_FORWARD_ALL_CONDITIONAL = 19,
    SSTYPE_CALL_BARRING_ALL = 20,
    SSTYPE_CALL_BARRING_OUTGOING = 21,
    SSTYPE_CALL_BARRING_OUTGOING_INTERNATIONAL = 22,
    SSTYPE_CALL_BARRING_OUTGOING_INTERNATIONAL_EX_HOME = 23,
    SSTYPE_CALL_BARRING_INCOMING = 24,
    SSTYPE_CALL_BARRING_INCOMING_ROAMING = 25,
    SSTYPE_CALL_BARRING_ALL_OUTGOING = 26,
    SSTYPE_CALL_BARRING_ALL_INCOMING = 27
};

enum TelSuppServiceResult {
    RSLT_NOT_SUPPORTED = 2,
    RSLT_PARAMETER_ERROR = 4
};

enum TelSuppServiceEvent {
    EVENT_CALL_WAITING = 0,
    EVENT_SIMPLE = 1,
    EVENT_CALL_FORWARD = 2,
    EVENT_CALL_BARRING = 3,
    EVENT_CLIR = 5,
    EVENT_USSD = 9
};

typedef CTelList<TelSuppServiceStatus> CTelSuppServiceStatusList;
typedef CTelList<TelBearer> CTelBearerList;
typedef CTelList<TelCLIRMode> CTelCLIRModeList;
typedef CTelList<TelCallBarringType> CTelCallBarringTypeList;
typedef CTelList<TelCallForwardReason> CTelCallForwardReasonList;
typedef CTelList<CHBString> CTelStringList;
typedef CTelList<int> CTelIntList;

class CSuppServicesFSM {
public:
    void trigger(int event) __asm__("FUN_09219f44");

    const CTelSuppServiceStatusList &getStatus() const { return m_status; }
    const int &getAction() const { return m_action; }
    void setStatus(const CTelSuppServiceStatusList &value) { m_status = value; }
    const CTelBearerList &getBearers() const { return m_bearers; }
    void setBearers(const CTelBearerList &value) { m_bearers = value; }
    const CTelCLIRModeList &getClirModes() const { return m_clirModes; }
    void setClirModes(const CTelCLIRModeList &value) { m_clirModes = value; }
    const CTelCallBarringTypeList &getBarringTypes() const { return m_barringTypes; }
    void setBarringTypes(const CTelCallBarringTypeList &value) { m_barringTypes = value; }
    const CTelCallForwardReasonList &getForwardReasons() const { return m_forwardReasons; }
    void setForwardReasons(const CTelCallForwardReasonList &value) { m_forwardReasons = value; }
    const CTelStringList &getNumbers() const { return m_numbers; }
    void setNumbers(const CTelStringList &value) { m_numbers = value; }
    const CTelIntList &getNoReplyTimes() const { return m_noReplyTimes; }
    void setNoReplyTimes(const CTelIntList &value) { m_noReplyTimes = value; }
    const CTelIntList &getNumberTypes() const { return m_numberTypes; }
    void setNumberTypes(const CTelIntList &value) { m_numberTypes = value; }
    const CTelStringList &getUssdTexts() const { return m_ussdTexts; }
    void setUssdTexts(const CTelStringList &value) { m_ussdTexts = value; }
    const CTelIntList &getUssdCodings() const { return m_ussdCodings; }
    void setUssdCodings(const CTelIntList &value) { m_ussdCodings = value; }
    const CTelIntList &getUssdStates() const { return m_ussdStates; }
    void setUssdStates(const CTelIntList &value) { m_ussdStates = value; }

    const int &getType() const { return m_type; }
    const int &getResult() const { return m_result; }
    const int &getReason() const { return m_reason; }
    char m_0[0x60];
    int m_result;
    int m_reason;
    int m_type;
    int m_action;
    CTelSuppServiceStatusList m_status;
    CTelBearerList m_bearers;
    CTelCLIRModeList m_clirModes;
    CTelCallBarringTypeList m_barringTypes;
    CTelCallForwardReasonList m_forwardReasons;
    CTelStringList m_numbers;
    CTelIntList m_noReplyTimes;
    CTelIntList m_numberTypes;
    CTelStringList m_ussdTexts;
    CTelIntList m_ussdCodings;
    CTelIntList m_ussdStates;
    int m_handle;
    CHBString m_serviceCode;
};

class CSuppServices {
public:
    virtual void requestFinished();
    virtual void v1();
    virtual void sendCallForwarding(int result, int reason, int handle, const CTelSuppServiceStatusList &status, const CTelCallForwardReasonList &reasons,
        const CTelStringList &numbers, const CTelIntList &noReplyTimes, const CTelBearerList &bearers, const CTelIntList &numberTypes, const CHBString &serviceCode);
    virtual void sendCallWaiting(int result, int reason, int handle, const CTelSuppServiceStatusList &status, const CTelBearerList &bearers, const CHBString &serviceCode);
    virtual void sendCallBarring(int result, int reason, int handle, const CTelSuppServiceStatusList &status, const CTelCallBarringTypeList &types,
        const CTelBearerList &bearers, const CHBString &serviceCode);
    virtual void sendCLIR(int result, int reason, int handle, const CTelSuppServiceStatusList &status, const CTelCLIRModeList &modes, const CHBString &serviceCode);
    virtual void v6();
    virtual void sendStatus(int result, int reason, int handle, const CTelSuppServiceStatusList &status, const CHBString &serviceCode);
    virtual void sendUSSD(int result, int reason, int handle, const CTelStringList &texts, const CTelIntList &codings, const CTelIntList &states, const CHBString &serviceCode);
    virtual void sendResult(int result, int reason, int handle, const CHBString &serviceCode);

    CHBString getServiceCode() const __asm__("FUN_0899566c");
    const int &getResult() const { return m_fsm.getResult(); }
    const int &getReason() const { return m_fsm.getReason(); }
    const int &getType() const { return m_fsm.getType(); }
    const int &getAction() const { return m_fsm.getAction(); }
    CSuppServicesFSM &getFSM() { return m_fsm; }

    int m_4[3];
    CSuppServicesFSM m_fsm;
};

class CSuppServicesActionHandlerImpl {
public:
    virtual ~CSuppServicesActionHandlerImpl();
    void startService() __asm__("FUN_0899af20");
    void saveSuppService(const int &type, const int &action) __asm__("FUN_0899afbc");
    void saveSuppServiceResult(const int &result, const int &reason) __asm__("FUN_0899b050");
    void sendResult() __asm__("FUN_0899b0f0");
    void sendStatus() __asm__("FUN_0899b274");
    void sendCallWaiting() __asm__("FUN_0899b374");
    void sendUSSD() __asm__("FUN_0899b4c0");
    void sendCallForwarding() __asm__("FUN_0899b588");
    void sendCLIR() __asm__("FUN_0899b764");
    void sendCallBarring() __asm__("FUN_0899b8b0");
    void clearLists() __asm__("FUN_0899bb34");
    void reset() __asm__("FUN_0899bce8");
    void saveUSSD(const CHBString &text, const int &coding, const int &state) __asm__("FUN_0899bd70");
    void saveCallBarring(const TelSuppServiceStatus &status, const TelCallBarringType &type, const TelBearer &bearer) __asm__("FUN_0899c0d8");
    void saveCallWaiting(const TelSuppServiceStatus &status, const TelBearer &bearer) __asm__("FUN_0899c1c0");
    void saveCLIR(const TelSuppServiceStatus &status, const TelCLIRMode &mode) __asm__("FUN_0899c388");
    void saveCallForwarding(const TelSuppServiceStatus &status, const TelCallForwardReason &reason, const CHBString &number, const int &noReplyTime,
        const TelBearer &bearer, const int &numberType) __asm__("FUN_0899c550");

private:
    int m_4;
    CSuppServices *m_services;
};

#endif
