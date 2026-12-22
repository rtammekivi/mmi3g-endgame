/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN10CNavGeoPosC1Ev=0x08340410 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN12CNavPositionC1Ev=0x0833c870 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN13CNavValueListC1Ev=0x08141658 _ZN13CNavValueListD1Ev=0x08100ca8 _ZN9CNavRouteC1Ev=0x0833eed4 _ZN9CNavRouteC1ERK14CNavRoutePoint=0x0833ef78 _ZN9CNavRouteD1Ev=0x0833edd4 _ZN15CNavRouteRecordC1Ev=0x08569e24 _ZN15CNavRouteRecordD1Ev=0x08569dd8 _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsC1ERKS_=0x083453cc _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN15CNavRouteOptionC1Ev=0x0833d098 _ZN15CNavRouteOptionD1Ev=0x0833d48c _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZTV14CSPHNavSDSCtrl=0x09574df4 _ZN14CSPHNavSDSCtrlC1EP15CSPHNavPresCtrl=0x08598b74 _ZN14CSPHNavSDSCtrlD1Ev=0x08598ad0 _ZN14CSPHNavSDSCtrlD0Ev=0x08598a0c _ZN22CSGNavSdsEventListenerC2Ev=0x08dd09b4 _ZN22CSGNavSdsEventListenerD2Ev=0x08dd09d8 _ZN24CSGNavLiPoiEventListenerC2Ev=0x08178e28 _ZN24CSGNavLiPoiEventListenerD2Ev=0x08178e4c _ZN22CSGNavAppEventListenerC2Ev=0x08108aec _ZN22CSGNavAppEventListenerD2Ev=0x08108b10 _ZN5SdsAhC1EP14CSPHNavSDSCtrlP15CSPHNavPresCtrl=0x0859e420 _ZN7CSdsFSMC1EP5SdsAh=0x085a9970 _ZdlPv=0x0807e414 _ZN14CSPHNavSDSCtrl12processEventERK28CSGNavLiPoiNotificationEvent=0x08597c1c _ZN14CSPHNavSDSCtrl12processEventERK26CSGNavAppNotificationEvent=0x085984f4 */
#include "CSPHNavSDSCtrl.h"

extern const CHBTraceInfo traceSdsCtrl __asm__("d_09ce13b4");
extern const CHBTraceInfo traceSdsLiPoiEvents __asm__("d_09ce1390");
extern const CHBTraceInfo traceSdsNavEvents __asm__("d_09ce139c");
extern const char sSdsCtrlFile[] __asm__("s_09574e78");
extern const char sOrtho[] __asm__("s_09574e8c");
extern const char sOrthoPho[] __asm__("s_09574e94");
extern const char sEmpty[] __asm__("s_09574f1c");
extern const char sConvert[] __asm__("s_09574f6c");
extern const char sSetPoiAttribute[] __asm__("s_09574fc0");
extern const char sFileGet[] __asm__("s_09575014");
extern const char sScl[] __asm__("s_09575090");
extern const char sSct[] __asm__("s_09575094");
extern const char sTef[] __asm__("s_09575098");
extern const char sSml[] __asm__("s_0957509c");
extern const char sUnknownFileType[] __asm__("s_095750a0");
extern const char sPscl[] __asm__("s_095750c8");
extern const char sOscl[] __asm__("s_095750d0");
extern const char sUnknownInputType[] __asm__("s_095750d8");
extern const char sFirstSpeakable[] __asm__("s_095752a4");
extern const char sDestinationDataTypeGet[] __asm__("s_095752d4");
extern const char sSetDestination[] __asm__("s_0957530c");
extern const char sDot[] __asm__("s_09575394");
extern const char sAbort[] __asm__("s_09575398");
extern const char sNoCountry[] __asm__("s_095753bc");
extern const char sFileInfo[] __asm__("s_09575594");
extern const char sUnknownInputMode[] __asm__("s_095755dc");
extern const char sSdsProxy[] __asm__("s_09575608");
extern const char sNat[] __asm__("s_09575614");
extern const char sEnterRoute[] __asm__("s_09576180");
extern const char sInvalidIndex[] __asm__("s_095761cc");
extern const char sEmptyRoute[] __asm__("s_0957622c");
extern const char sResultOk[] __asm__("s_09575104");
extern const char sResultInvalid[] __asm__("s_09575110");
extern const char sResultDataOk[] __asm__("s_09575120");
extern const char sResultDataInvalid[] __asm__("s_09575130");
extern const char sResultRequestError[] __asm__("s_09575144");
extern const char sResultRequestBusy[] __asm__("s_0957515c");
extern const char sUnknownResult[] __asm__("s_095753f4");
extern const char sUnknownLiPoiResult[] __asm__("s_09575170");
extern const char sProcessLiPoiEvent[] __asm__("s_09575180");
extern const char sLiPoiEventFailed[] __asm__("s_095751c0");
extern const char sLiResult[] __asm__("s_09575208");
extern const char sRiLocation[] __asm__("s_0957523c");
extern const char sRiLocationError[] __asm__("s_09575268");
extern const char sProcessNavEvent[] __asm__("s_09575404");
extern const char sNavEventFailed[] __asm__("s_09575448");
extern const char sTransformResult[] __asm__("s_0957548c");
extern const char sDetailsError[] __asm__("s_095754d8");
extern const char sDetails[] __asm__("s_09575514");
extern const char sSpeakableError[] __asm__("s_09575550");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void normalizePoiAttribute(const CHBString &value, CHBString &result) __asm__("FUN_085ccf6c");

void CSPHNavSDSCtrl::convertColumns(const int &columns, CHBString &text)
{
    switch (columns) {
    case 0:
        text = sOrtho;
        break;
    case 1:
        text = sOrthoPho;
        break;
    }
}

void CSPHNavSDSCtrl::convertDestinationTypeToSelectionCriterionType(const int &from, int &to)
{
    switch (from) {
    case 0:
        to = 16;
        m_proxy->setSelectionLevel(1);
        break;
    case 1:
        to = 2;
        m_proxy->setSelectionLevel(1);
        break;
    case 2:
        to = 1;
        m_proxy->setSelectionLevel(1);
        break;
    case 3:
        to = 5;
        m_proxy->setSelectionLevel(1);
        break;
    case 8:
        to = 4;
        m_proxy->setSelectionLevel(1);
        break;
    case 4:
        to = 256;
        m_proxy->setSelectionLevel(1);
        break;
    case 5:
        to = 3;
        m_proxy->setSelectionLevel(1);
        break;
    case 6:
        to = 6;
        m_proxy->setSelectionLevel(1);
        break;
    case 9:
    case 4096:
        to = 4096;
        m_proxy->setSelectionLevel(1);
        break;
    case 10:
    case 4097:
        to = 4097;
        m_proxy->setSelectionLevel(1);
        break;
    case 11:
        to = 3;
        m_proxy->setSelectionLevel(2);
        break;
    default:
        to = 0;
        break;
    }
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sConvert, from, to);
}

void CSPHNavSDSCtrl::requestSdsSetPoiAttribute(const int &type, const CHBString &value, const unsigned char &inputLevel)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sSetPoiAttribute, type, value.c_str(), inputLevel);
    CHBString attribute;
    m_fsm->m_destinationPending = 0;
    m_fsm->requestReset();
    normalizePoiAttribute(value, attribute);
    int destinationType = type;
    int criterion;
    convertDestinationTypeToSelectionCriterionType(destinationType, criterion);
    m_proxy->requestSetPoiAttribute(this, criterion, attribute, inputLevel + m_inputLevel);
}

void CSPHNavSDSCtrl::requestSdsFileGet(const int &fileType, const int &destinationType, const int &inputType, const CHBString &language,
                                       const CHBString &fileName)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sFileGet, fileType, destinationType, inputType, language.c_str(), fileName.c_str());
    CHBString file;
    CHBString input;
    int criterion;
    convertDestinationTypeToSelectionCriterionType(destinationType, criterion);
    switch (fileType) {
    case 0:
        file = sScl;
        break;
    case 1:
        file = sSct;
        break;
    case 3:
        file = sTef;
        break;
    case 2:
        file = sSml;
        break;
    default:
        if (trace.isEnabled(2))
            trace.critical(sUnknownFileType, fileType);
        file = sScl;
        break;
    }
    switch (inputType) {
    case 0:
        input = sPscl;
        break;
    case 1:
        input = sOscl;
        break;
    default:
        if (trace.isEnabled(2))
            trace.critical(sUnknownInputType, inputType);
        input = sOscl;
        break;
    }
    m_proxy->requestFileGet(this, file, criterion, input, language, fileName, m_format);
}

CHBString CSPHNavSDSCtrl::getCountry()
{
    CHBString country;
    m_location.getCountry(country);
    if (country.isEmpty()) {
        CNavLocation location;
        getVehicleRecord(m_ctrl).m_address.getLocation(location);
        location.getCountry(country);
    }
    return country;
}

void CSPHNavSDSCtrl::requestSdsCountryContent(const int &destinationType)
{
    int criterion;
    convertDestinationTypeToSelectionCriterionType(destinationType, criterion);
    m_proxy->requestCountryContent(this, criterion, getCountry());
}

void CSPHNavSDSCtrl::requestFirstSpeakableContent(const int &destinationType, const CHBString &fileName)
{
    CHBString request;
    CNavLocation location;
    int criterion;
    convertDestinationTypeToSelectionCriterionType(destinationType, criterion);
    location = m_location;
    switch (destinationType) {
    case 1:
    case 6:
    case 11:
        removeFollowingCriterion(location, 1);
        break;
    case 0:
    case 5:
        removeFollowingCriterion(location, 2);
        break;
    case 8:
        removeFollowingCriterion(location, 3);
        break;
    default:
        location.removeFirst(criterion);
        break;
    }
    location.set(criterion, CHBString(sEmpty));
    location.set(NAV_LD_TOWN_CHARACTERS, CHBString(sEmpty));
    request.format(sFirstSpeakable, fileName.c_str());
    m_ctrl->m_navAppProxy->requestLI_GetSpeakableContent(this, location, request);
}

void CSPHNavSDSCtrl::requestSdsNaviDestinationDataTypeGet()
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sDestinationDataTypeGet);
    CHBString country;
    CNavLocation location;
    country = getCountry();
    if (!country.isEmpty()) {
        location.setCountry(country);
        location.set(6, CHBString(sEmpty));
        location.set(NAV_LD_TOWN_CHARACTERS, CHBString(sEmpty));
        m_fsm->m_location = location;
        m_fsm->requestDestinationDataType();
    } else {
        m_ctrl->responseSdsNaviDestinationDataTypeGetResult(2);
    }
}

void CSPHNavSDSCtrl::requestSdsSetDestination(const int &destinationType, const CHBString &destinationValue,
                                              const unsigned short &refinementLevel, const CHBString &fileName, const int &columns)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sSetDestination, destinationType, destinationValue.c_str(), refinementLevel, fileName.c_str(), columns);
    m_fsm->m_destinationPending = 1;
    CHBString value;
    CHBString columnText;
    convertColumns(columns, columnText);
    if (destinationType == 3) {
        CHBStringIterator dot = destinationValue.find(CHBString(sDot));
        value = destinationValue.left(dot);
    } else {
        value = destinationValue;
    }
    int type = destinationType;
    int criterion;
    convertDestinationTypeToSelectionCriterionType(type, criterion);
    if (m_crossingPending && criterion == 2) {
        m_crossingRequested = 1;
    } else {
        m_crossingPending = 0;
        m_crossingRequested = 0;
    }
    if (!(value == m_lastDestination)) {
        m_lastDestination = value;
        m_details = CNavLocationDetails();
    }
    m_proxy->requestSetDestination(this, criterion, value, refinementLevel, fileName, columnText, 1);
}

void CSPHNavSDSCtrl::requestSdsAbort()
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sAbort);
    CHBString country;
    CNavLocation location;
    m_inputLevel = 0;
    country = getCountry();
    if (!country.isEmpty()) {
        location.setCountry(getCountry());
        m_proxy->requestSetCurrentLD(this, location, 1);
    } else if (trace.isEnabled(2)) {
        trace.critical(sNoCountry);
    }
}

void CSPHNavSDSCtrl::requestSdsFileInfo(const int &destinationType, const int &inputMode)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sFileInfo, destinationType, inputMode);
    CHBString input;
    int criterion;
    convertDestinationTypeToSelectionCriterionType(destinationType, criterion);
    switch (inputMode) {
    case 0:
        input = sPscl;
        break;
    case 1:
        input = sOscl;
        break;
    default:
        input = sOscl;
        if (trace.isEnabled(2))
            trace.critical(sUnknownInputMode, inputMode);
        break;
    }
    if (destinationType == 11) {
        CNavPosition position;
        m_ctrl->m_vehiclePosition.getPosition(position);
        int state;
        CNavLocation location(m_proxy->getCurrentLD(state));
        if (state == NAV_STATE_VALID) {
            location.set(NAV_LD_GEO_POS, position.getCoordinates());
            m_proxy->requestSetCurrentLD(this, location, 1);
        }
    }
    m_proxy->requestFileInfo(this, criterion, input);
}

CSPHNavSDSCtrl::~CSPHNavSDSCtrl()
{
    if (m_handler)
        delete m_handler;
    if (m_fsm)
        delete m_fsm;
}

CSPHNavSDSCtrl::CSPHNavSDSCtrl(CSPHNavPresCtrl *ctrl)
    : m_proxy(CSGNavSdsProxy::createProxy(sSdsProxy)), m_ctrl(ctrl), m_operable(1), m_handler(new SdsAh(this, m_ctrl)),
      m_fsm(new CSdsFSM(m_handler)), m_inputLevel(0), m_format(sNat), m_220(0), m_crossingPending(0), m_crossingRequested(0),
      m_poiShortcutPending(0)
{
    if (!m_handler)
        hbAssertFailed(57, sSdsCtrlFile);
    if (!m_fsm)
        hbAssertFailed(58, sSdsCtrlFile);
    m_fsm->start();
    m_proxy->requestNotification(0xc0000001, this);
    m_proxy->requestNotification(0xc0000005, this);
    m_proxy->requestNotification(0xc0000002, this);
    m_proxy->requestNotification(0xc0000003, this);
    m_ctrl->m_liPoiProxy->requestNotification(0xc000003e, this);
}

void CSPHNavSDSCtrl::requestEnterApplicationWithRmPersistentRoute(int index)
{
    CHBTrace trace(&traceSdsCtrl);
    if (trace.isEnabled(64))
        trace.debug(sEnterRoute, index);
    CNavRouteRecord record;
    record = m_ctrl->m_persistentRoute;
    CNavRoute route;
    record.getRoute(route);
    CNavLocationDetails details;
    int validIndex = index;
    if (index < 0 || index >= route.size()) {
        if (trace.isEnabled(2))
            trace.critical(sInvalidIndex);
        validIndex = 0;
    }
    if (route.size() > 0) {
        details = route.getDestination(validIndex);
        CNavLocation location;
        location = details.getDescription();
        mergeLocationDetails(location, details.getDetails());
        location.remove(NAV_LD_NAV_ID);
        m_proxy->requestSetCurrentLD(this, location, 1);
    } else if (trace.isEnabled(2)) {
        trace.critical(sEmptyRoute);
    }
}

void CSPHNavSDSCtrl::processEvent(const CSGNavLiPoiNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    CHBTrace trace(&traceSdsLiPoiEvents);
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownLiPoiResult, type); break;
    }
    if (trace.isEnabled(64))
        trace.debug(sProcessLiPoiEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sLiPoiEventFailed);
        return;
    }
    switch (event.m_id) {
    case 0x80000001:
        if (trace.isEnabled(64))
            trace.debug(sLiResult);
        m_fsm->responseCurrentLD();
        m_fsm->requestReset();
        break;
    case 0xc000003e: {
        if (trace.isEnabled(64))
            trace.debug(sRiLocation);
        int state;
        m_details = m_ctrl->m_liPoiProxy->getLI_LocationDetails(state);
        m_fsm->responseLocation();
        if (state != NAV_STATE_VALID) {
            if (trace.isEnabled(2))
                trace.critical(sRiLocationError);
            return;
        }
        break;
    }
    }
}

void CSPHNavSDSCtrl::processEvent(const CSGNavAppNotificationEvent &event)
{
    int type = event.m_resultType;
    CHBString text;
    switch (type) {
    case NAV_RESULT_OK: text = CHBString(sResultOk); break;
    case NAV_RESULT_INVALID: text = CHBString(sResultInvalid); break;
    case NAV_RESULT_DATA_OK: text = CHBString(sResultDataOk); break;
    case NAV_RESULT_DATA_INVALID: text = CHBString(sResultDataInvalid); break;
    case NAV_RESULT_REQUEST_ERROR: text = CHBString(sResultRequestError); break;
    case NAV_RESULT_REQUEST_BUSY: text = CHBString(sResultRequestBusy); break;
    default: text.format(sUnknownResult, type); break;
    }
    CHBTrace trace(&traceSdsNavEvents);
    if (trace.isEnabled(64))
        trace.debug(sProcessNavEvent, text.c_str(), event.m_id);
    if (isFailedResult(type)) {
        if (trace.isEnabled(2))
            trace.critical(sNavEventFailed);
        return;
    }
    switch (event.m_id) {
    case 0x8000000a:
        if (trace.isEnabled(64))
            trace.debug(sTransformResult);
        m_fsm->responseTransform();
        break;
    case 0x80000003: {
        int resultState;
        m_ctrl->m_navAppProxy->getResultCode(resultState);
        int state;
        CNavLocation location = m_ctrl->m_navAppProxy->getLI_TransformResult(state);
        if (resultState != NAV_STATE_VALID || state != NAV_STATE_VALID) {
            m_fsm->setTransformResult(CNavLocation());
            m_fsm->responseDetails();
            if (trace.isEnabled(2))
                trace.critical(sDetailsError);
            return;
        }
        if (trace.isEnabled(64))
            trace.debug(sDetails);
        m_fsm->setTransformResult(location);
        m_fsm->responseDetails();
        break;
    }
    case 0x80000006: {
        CHBString fileName;
        int state;
        fileName = m_ctrl->m_navAppProxy->getSpeakableContent(state);
        if (state != NAV_STATE_VALID) {
            m_ctrl->responseSdsSpeakableContentResult(1, CHBString(sEmpty));
            if (trace.isEnabled(2))
                trace.critical(sSpeakableError);
            return;
        }
        m_ctrl->responseSdsSpeakableContentResult(3, fileName);
        break;
    }
    }
}
