/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CLocationC1Ev=0x08343ed8 _ZN9CLocationC1ERKS_=0x08343194 _ZN9CLocationD1Ev=0x080ff20c _ZN18CNavStateContainerC1Ev=0x0807dd08 _ZN18CNavStateContainerC1ERKS_=0x0807d454 _ZN18CNavStateContainerD1Ev=0x0807d524 _ZN20CNavStateTextEncoderC1Ev=0x085cea44 _ZN20CNavStateTextEncoderD1Ev=0x085cea5c _ZN14CNavStateBytesC1Ev=0x0870920c _ZN14CNavStateBytesD1Ev=0x087091f4 */
#include "CSPHNavAudiNG3Impl.h"
#include "CNavStateContainer.h"

CLocation reduceToAddress(const CLocation &location) __asm__("FUN_085a17fc");
CLocation reduceToPosition(const CLocation &location) __asm__("FUN_085a1764");
int mergeLocationDetails(CLocation &location, const CLocation &details) __asm__("FUN_085a13b4");
void readLocation(CNavStateContainer &container, CLocation &location) __asm__("FUN_08344a24");
void convertFromContainer(CNavStateContainer &from, CNavStateBytes &to) __asm__("FUN_085cd5a0");
void convertToContainer(const CNavStateBytes &from, CNavStateContainer &to) __asm__("FUN_085cd460");

extern const CHBTraceInfo traceRestoreState __asm__("d_09ce0a14");
extern const char sRequestLiRestoreState[] __asm__("s_09565a78");
extern const char sUpdateLiCurrentState[] __asm__("s_09565aa4");
extern const char sLiNotPoi[] __asm__("s_09565acc");
extern const char sPrimary[] __asm__("s_09565ae8");
extern const char sGuidable[] __asm__("s_09565b04");
extern const char sDetail[] __asm__("s_09565b20");
extern const char sStateInTheNextLines[] __asm__("s_09565b38");
extern const char sText[] __asm__("s_09565410");
extern const char sSortByDistance[] __asm__("s_09565b68");
extern const char sSortAlphabetical[] __asm__("s_09565b90");
extern const CHBTraceInfo traceGetState __asm__("d_09ce0a08");
extern const char sResponseLiGetStateResult[] __asm__("s_09565558");
extern const char sGetUpdateLiCurrentState[] __asm__("s_09565594");
extern const char sGetLiNotPoi[] __asm__("s_095655bc");
extern const char sGetPrimary[] __asm__("s_095655d4");
extern const char sGetGuidable[] __asm__("s_095655ec");
extern const char sGetLiState[] __asm__("s_09565604");
extern const char sGetDetail[] __asm__("s_09565618");
extern const char sGetLiStateInTheNextLines[] __asm__("s_09565630");
extern const char sGetPoiStateInTheNextLines[] __asm__("s_09565660");
extern const char sGetPoiState[] __asm__("s_09565690");
extern const char sGetSortByDistance[] __asm__("s_095656a4");
extern const char sGetSortAlphabetical[] __asm__("s_095656c8");

void CSPHNavAudiNG3Impl::requestLiRestoreState(const CNavStateBytes &state)
{
    CHBTrace trace(&traceRestoreState);
    if (trace.isEnabled(64))
        trace.debug(sRequestLiRestoreState);
    CNavStateContainer spellerState;
    CNavStateContainer container;
    convertToContainer(state, container);
    int isUpdated;
    int isNotPoi;
    container.read(isUpdated);
    container.read(isNotPoi);
    setUpdateLiCurrentState(isUpdated);
    m_speller->queryState() = isNotPoi;
    if (trace.isEnabled(64))
        trace.debug(sUpdateLiCurrentState, isUpdated);
    if (trace.isEnabled(64))
        trace.debug(sLiNotPoi, isNotPoi);
    if (m_speller->isLiUpdated()) {
        CLocation location;
        CLocation guidable;
        readLocation(container, location);
        readLocation(container, guidable);
        m_speller->setLanguage(reduceToAddress(location));
        m_speller->setLocation(reduceToPosition(location));
        m_speller->m_guidable = guidable;
        if (trace.isEnabled(64))
            trace.debug(sPrimary, location.toString().c_str());
        if (trace.isEnabled(64))
            trace.debug(sGuidable, guidable.toString().c_str());
        CLocation detail;
        if (!isNotPoi) {
            readLocation(container, detail);
            if (trace.isEnabled(64))
                trace.debug(sDetail, detail.toString().c_str());
            mergeLocationDetails(location, detail);
        }
        location.remove(121);
        m_sds->requestSetCurrentLD(&m_spellerTask, location, 1);
        m_speller->setCurrentDetail(detail);
    }
    container.readRest(spellerState);
    m_speller->m_state = spellerState;
    {
        CHBString text;
        CNavStateTextEncoder encoder;
        encoder.encode(spellerState, text);
        if (trace.isEnabled(8)) {
            if (trace.isEnabled(64))
                trace.debug(sStateInTheNextLines, (unsigned int)text.length() / 2);
            for (CHBStringIterator position = text.begin(); position != text.end(); position.advance(position, 192)) {
                if (trace.isEnabled(64))
                    trace.debug(sText, text.mid(position, 192).c_str());
            }
        }
        if (isNotPoi) {
            m_speller->reset();
            m_speller->liRestoreStateCalled();
        } else {
            int sortOrder;
            container.read(sortOrder);
            if (sortOrder) {
                if (trace.isEnabled(64))
                    trace.debug(sSortByDistance);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sSortAlphabetical);
            }
            m_speller->m_sortOrder = sortOrder;
            m_speller->stop();
            m_speller->poiRestoreStateCalled();
        }
    }
}

void CSPHNavAudiNG3Impl::responseLiGetStateResult()
{
    CHBTrace trace(&traceGetState);
    if (trace.isEnabled(64))
        trace.debug(sResponseLiGetStateResult);
    CNavStateContainer container;
    int isNotPoi = m_speller->queryState();
    container.write(m_speller->isLiUpdated());
    container.write(isNotPoi);
    if (trace.isEnabled(64))
        trace.debug(sGetUpdateLiCurrentState, m_speller->isLiUpdated());
    if (trace.isEnabled(64))
        trace.debug(sGetLiNotPoi, isNotPoi);
    if (m_speller->isLiUpdated()) {
        int status = m_device->locationStatus();
        CLocation location(m_device->location());
        CLocation guidable(m_speller->m_guidable);
        CLocation position(m_speller->m_location);
        if (status == 2) {
            for (unsigned short i = 0; i < position.count(); i++)
                location.insert(0, position.element(i));
            container.writer().write(location);
            container.writer().write(guidable);
            if (trace.isEnabled(64))
                trace.debug(sGetPrimary, location.toString().c_str());
            if (trace.isEnabled(64))
                trace.debug(sGetGuidable, guidable.toString().c_str());
        } else if (trace.isEnabled(2)) {
            trace.critical(sGetLiState);
        }
        if (!isNotPoi) {
            container.writer().write(m_detail);
            if (trace.isEnabled(64))
                trace.debug(sGetDetail, m_detail.toString().c_str());
        }
    }
    if (isNotPoi) {
        int status = m_device->liStateStatus();
        CNavStateContainer liState(m_device->liState());
        if (status == 2) {
            CHBString text;
            CNavStateTextEncoder encoder;
            encoder.encode(liState, text);
            if (trace.isEnabled(8)) {
                if (trace.isEnabled(64))
                    trace.debug(sGetLiStateInTheNextLines, (unsigned int)text.length() / 2);
                for (CHBStringIterator position = text.begin(); position != text.end(); position.advance(position, 192)) {
                    if (trace.isEnabled(64))
                        trace.debug(sText, text.mid(position, 192).c_str());
                }
            }
            container.writer().write(liState);
        } else if (trace.isEnabled(2)) {
            trace.critical(sGetLiState);
        }
    } else {
        int status = m_device->poiStateStatus();
        CNavStateContainer poiState(m_device->poiState());
        if (status == 2) {
            CHBString text;
            CNavStateTextEncoder encoder;
            encoder.encode(poiState, text);
            if (trace.isEnabled(8)) {
                if (trace.isEnabled(64))
                    trace.debug(sGetPoiStateInTheNextLines, (unsigned int)text.length() / 2);
                for (CHBStringIterator position = text.begin(); position != text.end(); position.advance(position, 192)) {
                    if (trace.isEnabled(64))
                        trace.debug(sText, text.mid(position, 192).c_str());
                }
            }
            container.writer().write(poiState);
        } else if (trace.isEnabled(2)) {
            trace.critical(sGetPoiState);
        }
        if (m_sortOrder) {
            if (trace.isEnabled(64))
                trace.debug(sGetSortByDistance);
        } else {
            if (trace.isEnabled(64))
                trace.debug(sGetSortAlphabetical);
        }
        container.write(m_sortOrder);
    }
    CNavStateBytes state;
    convertFromContainer(container, state);
    responseLiGetState(state);
}
