#ifndef CSPHNAVSDSCTRL_H
#define CSPHNAVSDSCTRL_H

#pragma interface
#include "CHBTrace.h"
#include "CSPHNavTraceCtrl.h"
#include "SdsAh.h"

class CNavPoiFilter;
class CSGNavSdsNotificationEvent;

class CSGNavSdsEventListener {
public:
    CSGNavSdsEventListener();
    virtual ~CSGNavSdsEventListener();
    virtual void processEvent(const CSGNavSdsNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGNavLiPoiEventListener {
public:
    CSGNavLiPoiEventListener();
    virtual ~CSGNavLiPoiEventListener();
    virtual void processEvent(const CSGNavLiPoiNotificationEvent &event) = 0;

private:
    int m_data[3];
};

class CSGNavSdsProxy {
public:
    static CSGNavSdsProxy *createProxy(const char *name) __asm__("FUN_08dcfb20");
    void requestNotification(unsigned id, CSGNavSdsEventListener *listener) __asm__("FUN_08dcfb7c");
    int requestSetCurrentLD(CSGNavSdsEventListener *listener, const CNavLocation &location, int flags) __asm__("FUN_08dcfbe4");
    void setSelectionLevel(const int &level) __asm__("FUN_08dcfc58");
    int requestFileInfo(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &inputType) __asm__("FUN_08dcfc90");
    int requestFileGet(CSGNavSdsEventListener *listener, const CHBString &fileType, const int &criterion, const CHBString &inputType,
                       const CHBString &language, const CHBString &fileName, const CHBString &format) __asm__("FUN_08dcfd04");
    int requestSetDestination(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &value, unsigned short level,
                              const CHBString &fileName, const CHBString &columns, int flags) __asm__("FUN_08dcfda4");
    int requestCountryContent(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &country) __asm__("FUN_08dcfe40");
    int requestSetPoiAttribute(CSGNavSdsEventListener *listener, const int &criterion, const CHBString &value, unsigned char level) __asm__("FUN_08dcff08");
    void requestSelectCriterion(const int &criterion, const CHBString &value) __asm__("FUN_08dcff90");
    void requestValueList(const int &criterion, const CHBString &prefix) __asm__("FUN_08dcffe8");
    void requestPoiFilter(const CNavPoiFilter &filter) __asm__("FUN_08dd07bc");
    const CNavLocation &getCurrentLD(int &state) const { state = m_currentLDState; return m_currentLD; }

private:
    char m_pad0[124];
    CNavLocation m_currentLD;
    char m_pad156[20];
    int m_currentLDState;
};

class CNavVehicleAddress {
public:
    void getLocation(CNavLocation &location) const __asm__("FUN_085d06c8");

private:
    int m_data[8];
};

class CNavVehicleRecord {
public:
    int m_data[2];
    CNavVehicleAddress m_address;
};

const CNavVehicleRecord &getVehicleRecord(CSPHNavPresCtrl *ctrl) __asm__("FUN_0859755c");

class CSdsFSM {
public:
    CSdsFSM(SdsAh *handler);
    virtual ~CSdsFSM();
    static void *operator new(unsigned size) throw() __asm__("FUN_0807e738");
    void start() __asm__("FUN_085a9718");
    void setTransformResult(const CNavLocation &location) { m_transformResult = location; }
    void responseDetails() __asm__("FUN_085a99c4");
    void responseCurrentLD() __asm__("FUN_085a9c38");
    void responseTransform() __asm__("FUN_085a9d54");
    void responseLocation() __asm__("FUN_085aa078");
    void requestDestinationDataType() __asm__("FUN_085a9b1c");
    void requestReset() __asm__("FUN_085a9f5c");

private:
    char m_pad4[44];

public:
    int m_destinationPending;
    CNavLocation m_location;
    CNavLocation m_transformResult;
};

class CSPHNavSDSCtrl : public CSGNavSdsEventListener, public CSGNavLiPoiEventListener, public CSGNavAppEventListener {
public:
    CSPHNavSDSCtrl(CSPHNavPresCtrl *ctrl);
    virtual ~CSPHNavSDSCtrl();
    virtual void processEvent(const CSGNavSdsNotificationEvent &event);
    virtual void processEvent(const CSGNavLiPoiNotificationEvent &event);
    virtual void processEvent(const CSGNavAppNotificationEvent &event);
    void convertColumns(const int &columns, CHBString &text) __asm__("FUN_08597570");
    void convertDestinationTypeToSelectionCriterionType(const int &from, int &to) __asm__("FUN_085977b8");
    void requestSdsSetPoiAttribute(const int &type, const CHBString &value, const unsigned char &inputLevel) __asm__("FUN_0859796c");
    void requestSdsFileGet(const int &fileType, const int &destinationType, const int &inputType, const CHBString &language,
                           const CHBString &fileName) __asm__("FUN_08597a54");
    CHBString getCountry() __asm__("FUN_08597e78");
    void requestSdsCountryContent(const int &destinationType) __asm__("FUN_08597eec");
    void requestFirstSpeakableContent(const int &destinationType, const CHBString &fileName) __asm__("FUN_08597f40");
    void requestSdsNaviDestinationDataTypeGet() __asm__("FUN_08598090");
    void requestSdsSetDestination(const int &destinationType, const CHBString &destinationValue, const unsigned short &refinementLevel,
                                  const CHBString &fileName, const int &columns) __asm__("FUN_085981c4");
    void requestSdsPoiShortcutSet(const int &poiMode, const int &poiCategory) __asm__("FUN_08599334");
    void requestSdsSetPoiMode(const int &poiMode) __asm__("FUN_0859af2c");
    void requestSdsAbort() __asm__("FUN_085983b8");
    void requestSdsFileInfo(const int &destinationType, const int &inputMode) __asm__("FUN_0859887c");
    void requestEnterApplicationWithRmPersistentRoute(int index) __asm__("FUN_0859ad68");

private:
    CSGNavSdsProxy *m_proxy;
    CSPHNavPresCtrl *m_ctrl;
    char m_pad56[8];
    int m_operable;
    SdsAh *m_handler;
    CSdsFSM *m_fsm;
    CNavLocation m_location;
    unsigned char m_inputLevel;
    CNavLocationDetails m_details;
    CHBString m_format;
    CHBString m_lastDestination;
    int m_220;
    int m_crossingPending;
    int m_crossingRequested;
    int m_poiShortcutPending;
};

#endif
