#ifndef CTELEPHONYDEVICEPHONECLIENTBASEIMPL_H
#define CTELEPHONYDEVICEPHONECLIENTBASEIMPL_H

#pragma interface

#include "CTelephonyPhone.h"

class CTelephonyDevicePhoneClientListener {
public:
    virtual ~CTelephonyDevicePhoneClientListener();
    virtual void processNotificationEvent(const void *event);
    virtual void processUpdateEvent(const void *event);

private:
    int m_4[2];
};

class CHBProxyClient {
public:
    virtual ~CHBProxyClient();

private:
    int m_4[3];
};

class CTelephonyDevicePhoneClientBase : public CHBProxyClient, public CTelephonyDevicePhoneClientListener {
public:
    CTelephonyDevicePhoneClientBase(int instance);
    virtual ~CTelephonyDevicePhoneClientBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    void detach() __asm__("FUN_08fe0e58");
};

class CTelephonyDevicePhoneClientBaseImpl : public CTelephonyDevicePhoneClientBase, public CHBTimerListener {
public:
    CTelephonyDevicePhoneClientBaseImpl(CTelephonyPhone *phone, int instance);
    virtual ~CTelephonyDevicePhoneClientBaseImpl();
    virtual void processTimerEvent(const void *event);
    void requestRestoreFactorySettingsFailed(int error) __asm__("FUN_08990010");
    void requestGetDriverInfoFailed(int error) __asm__("FUN_089900f8");
    void onCallListUpdate(const int &count, const int &status) __asm__("FUN_08990a78");
    void triggerNetworkSearch(int id) __asm__("FUN_08990bac");
    void responseReadEmergencyNumbers(const int &result, int count, const CEmergencyNumberList &numbers)
        __asm__("FUN_08990c28");
    void requestMPY_ReplaceFailed(int error) __asm__("FUN_08990f50");
    void responseMPY_Replace(const int &result, const int &reason) __asm__("FUN_08991008");
    void requestMPY_SwapFailed(int error) __asm__("FUN_08991348");
    void responseMPY_Swap(const int &result, const int &reason) __asm__("FUN_08991400");
    void requestRH_RejectFailed(int error) __asm__("FUN_089914b0");
    void requestRH_AcceptFailed(int error) __asm__("FUN_089915e8");
    void requestRH_HoldFailed(int error) __asm__("FUN_08991720");
    void requestHangupAllFailed(int error) __asm__("FUN_08991c30");
    void responseHangupAll(const int &result, const int &reason) __asm__("FUN_08991cf8");
    void requestHangupFailed(int error) __asm__("FUN_08991db8");
    void responseReadOperatorList(const int &result, int count, const COperatorList &operators, const int &reason)
        __asm__("FUN_089921e4");
    void responsePINActivation(const int &result) __asm__("FUN_0899244c");
    void onTemperatureLevelUpdate(const int &level, const int &validity) __asm__("FUN_0898d808");
    void onTemperatureUpdate(const int &result, int value) __asm__("FUN_0898dac8");
    void onRegisterStatusUpdate(const int &status, const int &validity) __asm__("FUN_0898e628");
    void onSupportedFeaturesUpdate(const CTelSupportedFeatures &supported, const int &validity) __asm__("FUN_0898e934");

private:
    int convertError(const int &error) __asm__("FUN_0898fc60");
    int convertResult(const int &result) __asm__("FUN_0898f598");
    int convertCallResult(const int &result, const int &reason) __asm__("FUN_0898fa7c");
    int startNetworkSearch(int mode) __asm__("FUN_0898df84");
    void processCallActionResult(CTelList<int> states, int result) __asm__("FUN_08990850");
    void responsePendingNetworkSearch(const CNetworkProviderList &providers, const int &result)
        __asm__("FUN_08991f00");

    CTelephonyPhone *m_phone;
    CHBTimer *m_retryTimer;
    CHBTimer m_searchTimer;
    int m_searchId;
    int m_searchState;
    CHBString m_operator;
    CTelList<int> m_pendingSearches;
};

#endif
