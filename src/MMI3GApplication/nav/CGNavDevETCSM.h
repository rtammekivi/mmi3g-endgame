#ifndef CGNAVDEVETCSM_H
#define CGNAVDEVETCSM_H

#pragma interface

#include "CGNavDevRGSM.h"
#include "CGNavDevValueListGet.h"

struct CGNavDevAbbreviation {
    CGNavDevAbbreviation();
    ~CGNavDevAbbreviation();

    CHBString m_name;
    CHBString m_abbreviation;
};

struct CGNavDevAbbreviationRequest {
    CGNavDevAbbreviationRequest();
    CGNavDevAbbreviationRequest(const CGNavDevAbbreviationRequest &other);
    ~CGNavDevAbbreviationRequest();
    CGNavDevAbbreviationRequest &operator=(const CGNavDevAbbreviationRequest &other) __asm__("FUN_08d9ca48");

    CHBString m_country;
    CHBString m_countrySet;
    int m_requestHandle;
};

template <> CHBList<CGNavDevAbbreviation>::CHBList();
template <> CHBList<CGNavDevAbbreviation>::~CHBList();
template <> CGNavDevAbbreviation &CHBList<CGNavDevAbbreviation>::operator[](int i) __asm__("FUN_08d9d6c4");
template <> void CHBList<CGNavDevAbbreviation>::append(const CGNavDevAbbreviation &value) __asm__("FUN_08d9f09c");
template <> CHBList<CGNavDevAbbreviationRequest>::CHBList();
template <> CHBList<CGNavDevAbbreviationRequest>::~CHBList();
template <> CGNavDevAbbreviationRequest &CHBList<CGNavDevAbbreviationRequest>::operator[](int i) __asm__("FUN_08d9d878");
template <> void CHBList<CGNavDevAbbreviationRequest>::remove(int first, int last) __asm__("FUN_08d9e238");

class CGNavDevETCSM : public CGNavDevMachine, public CGNavDevValueListListener, public CGNavDevCommandListener {
public:
    enum State {
        STATE_IDLE,
        STATE_SETTING_DEMO_MODE,
        STATE_GETTING_COUNTRY,
        STATE_TRANSLATING_CRITERIA,
        STATE_GETTING_COUNTRY_SET
    };

    CGNavDevETCSM(CGNavDevCtrl *controller, int usesCountrySet);
    virtual void processMessage(const CGNavDevMessage &message) __asm__("FUN_08d9d8b0");
    virtual void processError(const CGNavDevMessage &message) __asm__("FUN_08d9cc20");
    virtual CHBString stateText() const __asm__("FUN_08d9d138");
    virtual ~CGNavDevETCSM();
    virtual void translateCriteria(const CGNavDevIntList &criteria, const int &isSorted) __asm__("FUN_08d9e5b8");
    virtual void setDemoModeState(int isOn);
    virtual void processDetailGet(CGNavDevDetailGet *command) __asm__("FUN_08d9f0c4");
    virtual void processDetailGetError(CGNavDevDetailGet *command) __asm__("FUN_08d9e43c");
    virtual void processDetailGetRelease();
    virtual void processValueListGet(CGNavDevValueListGet *command) __asm__("FUN_08d9df5c");
    virtual void processValueListGetError(CGNavDevValueListGet *command) __asm__("FUN_08d9d228");
    virtual void processValueListGetRelease();
    virtual void processValueListGetEnd(CGNavDevValueListGet *command);
    virtual const char *stateName() const __asm__("FUN_08d9d104");
    virtual void collectCriteria(const CGNavDevValueList &list) __asm__("FUN_08d9e8ac");
    virtual void sortToOriginalOrder() __asm__("FUN_08d9e778");
    void triggerCommand(const unsigned short &command, const unsigned short &parameter, const CHBString &text) __asm__("FUN_08d9ca80");
    void setACLineCommand(const CHBString &command) __asm__("FUN_08d9cea4");
    void setMetricSystem(const int &metricSystem) __asm__("FUN_08d9c9d0");
    void setDemoMode(int isOn, int useSpeechOutput) __asm__("FUN_08d9cf18");

private:
    CGNavDevETCSM *self() { return this; }
    unsigned short sendACLineCommand(const CHBString &command) __asm__("FUN_08d9cde8");
    int processRequestInCache(const CGNavDevAbbreviationRequest &request) __asm__("FUN_08d9d6fc");
    void processRequest(const CGNavDevAbbreviationRequest &request) __asm__("FUN_08d9dd38");
    void processRequestQueue() __asm__("FUN_08d9e2b0");

    int m_usesCountrySet;
    int m_isDemoModeOn;
    CHBString m_command;
    CGNavDevValueListGet m_valueListGet;
    CGNavDevIntList m_criteria;
    CGNavDevValues m_values;
    int m_isSorted;
    int m_248;
    CNavGeoPos m_position;
    int m_commandHandle;
    int m_demoModeHandle;
    CHBString m_country;
    CHBString m_countrySet;
    CHBList<CGNavDevAbbreviation> m_abbreviations;
    CGNavDevDetailGet m_countryGet;
    CGNavDevDetailGet m_countrySetGet;
    CGNavDevAbbreviationRequest m_request;
    CHBList<CGNavDevAbbreviationRequest> m_requests;
};

#endif
