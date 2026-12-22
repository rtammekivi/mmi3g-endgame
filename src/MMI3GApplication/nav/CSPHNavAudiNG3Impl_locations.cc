/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavPositionC1Ev=0x08340410 _ZN12CNavPositionD1Ev=0x0834043a _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationD1Ev=0x080ff20c */
#include "CSPHNavAudiNG3Impl.h"

CLocation reduceToAddress(const CLocation &location) __asm__("FUN_085a17fc");
CLocation reduceToPosition(const CLocation &location) __asm__("FUN_085a1764");
int mergeLocationDetails(CLocation &location, const CLocation &details) __asm__("FUN_085a13b4");
void convertCriterion(const int &selectionCriterion, int &criterion) __asm__("FUN_085ccea2");

extern const CHBTraceInfo traceLanguage __asm__("d_09ce0a14");
extern const CHBTraceInfo tracePoi __asm__("d_09ce09e4");
extern const char noText[] __asm__("d_09564c30");
extern const char sCSPHNavAudiNG3ImplRequestLiGetLocationDescriptionTransformLocationInTheNextLine[] __asm__("s_095656ec");
extern const char sLocS[] __asm__("s_09565748");
extern const char sDetS[] __asm__("s_09565750");
extern const char sGuidableS[] __asm__("s_09565758");
extern const char sCSPHNavAudiNG3ImplRequestGetDetailsForLDLocationInTheNextLines[] __asm__("s_09565768");
extern const char s_requestLiSetCurrentLD[] __asm__("s_0956653c");
extern const char sPrimaryLDS[] __asm__("s_095657b0");
extern const char sDetailLDS[] __asm__("s_095657c0");
extern const char sGuidableLDS[] __asm__("s_095657d0");
extern const char sCSPHNavAudiNG3ImplRequestPoiSetContextLocationInTheNextLines[] __asm__("s_09565834");
extern const char sCSPHNavAudiNG3ImplRequestLiStartSpellerSelectionCriterionIRemoveZipCodeIRemoveTownIRemoveStreet[] __asm__("s_0956587c");
extern const char sCSPHNavAudiNG3ImplRequestLiStartMultiCriteriaSpellerCriterion1ICriterion2IRemoveZipCodeIRemoveTown[] __asm__("s_095658f8");

void CSPHNavAudiNG3Impl::requestLiGetLocationDescriptionTransform(const CTransformDescriptions &descriptions)
{
    CLocation location;
    descriptions.m_location.read(location);
    CLocation detail;
    descriptions.m_detail.read(detail);
    CLocation guidable;
    descriptions.m_guidable.read(guidable);
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiGetLocationDescriptionTransformLocationInTheNextLine);
    if (trace.isEnabled(64))
        trace.debug(sLocS, location.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sDetS, detail.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sGuidableS, guidable.toString().c_str());
    CNavPosition position;
    if (location.position(124, position)) {
        m_speller->m_hasPosition = 1;
        m_speller->m_position = position;
    } else {
        m_speller->m_hasPosition = 0;
    }
    m_speller->m_transformLocation = location;
    m_speller->m_transformDetail = detail;
    m_speller->reset();
    m_speller->transform();
}

void CSPHNavAudiNG3Impl::requestGetDetailsForLD(const CLocationDescriptions &descriptions)
{
    CLocation detail;
    descriptions.m_detail.read(detail);
    if (detail.has(124)) {
        requestPoiDetails(descriptions);
    } else {
        CLocation primary;
        CLocation guidable;
        descriptions.m_location.read(primary);
        descriptions.m_guidable.read(guidable);
        primary.remove(121);
        CHBTrace trace(&tracePoi);
        if (trace.isEnabled(64))
            trace.debug(sCSPHNavAudiNG3ImplRequestGetDetailsForLDLocationInTheNextLines);
        if (trace.isEnabled(64))
            trace.debug(sPrimaryLDS, primary.toString().c_str());
        if (trace.isEnabled(64))
            trace.debug(sDetailLDS, detail.toString().c_str());
        if (trace.isEnabled(64))
            trace.debug(sGuidableLDS, guidable.toString().c_str());
        m_speller->m_language = primary;
        m_speller->requestDetails();
    }
}

void CSPHNavAudiNG3Impl::requestPoiSetContext(const CLocationDescriptions &descriptions)
{
    CLocation primary;
    CLocation detail;
    CLocation guidable;
    descriptions.m_location.read(primary);
    descriptions.m_detail.read(detail);
    descriptions.m_guidable.read(guidable);
    primary.remove(121);
    CHBTrace trace(&tracePoi);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestPoiSetContextLocationInTheNextLines);
    if (trace.isEnabled(64))
        trace.debug(sPrimaryLDS, primary.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sDetailLDS, detail.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sGuidableLDS, guidable.toString().c_str());
    m_speller->m_language = primary;
    m_speller->m_contextDetail = detail;
    int state = 0;
    m_speller->m_contextState = state;
    m_speller->setContext();
}

void CSPHNavAudiNG3Impl::requestLiStartSpeller(const int &selectionCriterion, const int &removeZipCode,
                                               const int &removeTown, const int &removeStreet)
{
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiStartSpellerSelectionCriterionIRemoveZipCodeIRemoveTownIRemoveStreet,
                    selectionCriterion, removeZipCode, removeTown, removeStreet);
    m_selectionCriterion = selectionCriterion;
    setUpdateLiCurrentState(0);
    m_speller->setLocation(CLocation());
    int criterion;
    convertCriterion(selectionCriterion, criterion);
    int isZipCodeRemoved = removeZipCode;
    int isTownRemoved = removeTown;
    int isStreetRemoved = removeStreet;
    switch (selectionCriterion) {
    case 0x8000:
    case 0x8001:
    case 0x8002:
    case 0x8003:
    case 0x8006:
    case 0x8007:
    case 0x8008:
    case 0x8009: {
        int state = 0;
        m_speller->m_query.m_state = state;
        m_speller->startCriterion(int(selectionCriterion));
        break;
    }
    default:
        m_speller->m_query.m_state = 1;
        m_speller->m_criterion = criterion;
        m_speller->setText(noText);
        m_speller->m_removeZipCode = isZipCodeRemoved;
        m_speller->m_removeTown = isTownRemoved;
        m_speller->m_removeStreet = isStreetRemoved;
        m_speller->reset();
        m_speller->startSpeller();
        break;
    }
}

void CSPHNavAudiNG3Impl::requestLiStartMultiCriteriaSpeller(const int &criterion1, const int &criterion2,
                                                            const int &removeZipCode,
                                                            const int &removeTown,
                                                            const int &removeStreet)
{
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(sCSPHNavAudiNG3ImplRequestLiStartMultiCriteriaSpellerCriterion1ICriterion2IRemoveZipCodeIRemoveTown,
                    criterion1, criterion2, removeZipCode, removeTown, removeStreet);
    setUpdateLiCurrentState(0);
    m_speller->setLocation(CLocation());
    m_speller->m_query.m_state = 1;
    int first;
    int second;
    convertCriterion(criterion1, first);
    convertCriterion(criterion2, second);
    int isZipCodeRemoved = removeZipCode;
    int isTownRemoved = removeTown;
    int isStreetRemoved = removeStreet;
    m_speller->m_criterion = first;
    m_speller->m_secondCriterion = second;
    m_speller->setText(noText);
    m_speller->m_removeZipCode = isZipCodeRemoved;
    m_speller->m_removeTown = isTownRemoved;
    m_speller->m_removeStreet = isStreetRemoved;
    m_speller->reset();
    m_speller->startCriteria();
}

void CSPHNavAudiNG3Impl::requestLiSetCurrentLD(const CTransformDescriptions &descriptions)
{
    CHBTrace trace(&traceLanguage);
    if (trace.isEnabled(64))
        trace.debug(s_requestLiSetCurrentLD);
    m_currentDescription = descriptions;
    CLocation location;
    CLocation address;
    CLocation detail;
    CLocation guidable;
    CLocation position;
    CHBString name;
    descriptions.m_location.read(location);
    descriptions.m_detail.read(detail);
    descriptions.m_guidable.read(guidable);
    if (trace.isEnabled(64))
        trace.debug(sLocS, location.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sDetS, detail.toString().c_str());
    if (trace.isEnabled(64))
        trace.debug(sGuidableS, guidable.toString().c_str());
    address = reduceToAddress(location);
    if (address.name(name) == CHBString(noText))
        address.remove(5);
    m_speller->m_language = address;
    position = reduceToPosition(location);
    m_speller->setLocation(position);
    m_speller->m_guidable = guidable;
    mergeLocationDetails(location, detail);
    location.remove(121);
    m_sds->requestSetCurrentLD(&m_spellerTask, location, 1);
    if (detail.has(121)) {
        m_speller->setQueryState(0);
        m_speller->setCurrentDetail(detail);
    } else {
        m_speller->setQueryState(1);
        m_speller->setCurrentDetail(CLocation());
    }
    setUpdateLiCurrentState(1);
    m_speller->reset();
    m_speller->trigger();
}
