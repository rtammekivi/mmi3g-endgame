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

template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::~CHBList();
template <> void CHBList<CHBString>::append(const CHBString &value) __asm__("FUN_08064d54");
template <> const CHBString &CHBList<CHBString>::operator[](int index) const __asm__("FUN_0806c590");

class CNavStopoverStatus {
public:
    int m_currentDestinationIndex;
    int m_finalDestinationIndex;
};

class CNavDatabaseId {
public:
    int size() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
};

class CSGNavSdsRequest;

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
    int requestFileFromDBID(CSGNavSdsEventListener *listener, const CHBString &coding, const CNavDatabaseId &id, const CHBString &language,
                            const CHBString &fileName, const CHBString &columns) __asm__("FUN_08dd06c4");
    void requestPoiFilter(const CNavPoiFilter &filter) __asm__("FUN_08dd07bc");
    const int &getCallResult(int &state) const { state = m_callResultState; return m_callResult; }
    const CNavStopoverStatus &getStopoverStatus(int &state) const { state = m_stopoverStatusState; return m_stopoverStatus; }
    const CNavLocation &getCurrentLD(int &state) const { state = m_currentLDState; return m_currentLD; }
    const CHBString &getFileName(int &state) const { state = m_fileNameState; return m_fileName; }
    const CHBString &getFileType(int &state) const { state = m_fileTypeState; return m_fileType; }
    const int &getFileStatus(int &state) const { state = m_fileStatusState; return m_fileStatus; }
    const int &getFileSize(int &state) const { state = m_fileSizeState; return m_fileSize; }
    const CHBList<CHBString> &getFileTypes(int &state) const { state = m_fileTypesState; return m_fileTypes; }
    const CHBList<CHBString> &getLanguages(int &state) const { state = m_languagesState; return m_languages; }
    const int &getDestinationResult(int &state) const { state = m_destinationResultState; return m_destinationResult; }
    const int &getItemCheck(int &state) const { state = m_itemCheckState; return m_itemCheck; }
    const int &getDestinationStatus(int &state) const { state = m_destinationStatusState; return m_destinationStatus; }
    const CHBString &getDestinationType(int &state) const { state = m_destinationTypeState; return m_destinationType; }
    const CHBString &getDestinationValue(int &state) const { state = m_destinationValueState; return m_destinationValue; }

private:
    CSGNavSdsRequest *createRequest(int kind) __asm__("FUN_08dcfb90");
    void track(unsigned attribute, int id, CSGNavSdsEventListener *listener) __asm__("FUN_08094130");
    void send(CSGNavSdsRequest *request) __asm__("FUN_08093164");

    char m_pad0[16];
    int m_requestId;
    char m_pad20[84];
    int m_callResult;
    char m_pad108[4];
    CNavStopoverStatus m_stopoverStatus;
    char m_pad120[4];
    CNavLocation m_currentLD;
    char m_pad156[4];
    int m_callResultState;
    char m_pad164[4];
    int m_stopoverStatusState;
    char m_pad172[4];
    int m_currentLDState;
    int m_fileStatusState;
    int m_fileTypeState;
    int m_fileNameState;
    int m_destinationValueState;
    int m_destinationTypeState;
    int m_destinationResultState;
    char m_pad204[8];
    int m_destinationStatusState;
    int m_fileSizeState;
    int m_fileTypesState;
    int m_itemCheckState;
    int m_languagesState;
    char m_pad232[20];
    CHBList<CHBString> m_fileTypes;
    CHBList<CHBString> m_languages;
    int m_fileSize;
    char m_pad288[4];
    CHBString m_fileName;
    int m_destinationResult;
    int m_destinationStatus;
    CHBString m_destinationType;
    CHBString m_destinationValue;
    int m_fileStatus;
    CHBString m_fileType;
    char m_pad320[8];
    int m_itemCheck;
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
    void responsePoiAttribute() __asm__("FUN_085a9e70");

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
    void requestSdsFileFromDBIDGet(const int &coding, const CNavDatabaseId &id, const CHBString &language, const CHBString &fileName,
                                   const int &columns) __asm__("FUN_085975b4");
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
    CNavStopoverStatus m_stopoverStatus;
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
