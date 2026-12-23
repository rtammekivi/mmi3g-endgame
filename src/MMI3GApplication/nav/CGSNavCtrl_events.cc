/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCtrl.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9b8");
extern const char emptyText[] __asm__("s_0984ff04");
extern const char destinationSetText[] __asm__("s_09850200");
extern const char setDestinationResultFormat[] __asm__("s_09850214");
extern const char poiAttributeSetText[] __asm__("s_09850294");
extern const char setPoiAttributeResultFormat[] __asm__("s_09850260");
extern const char copySessionText[] __asm__("s_098502a8");
extern const char timeoutText[] __asm__("s_0984fd24");
extern const char getDestinationResultFormat[] __asm__("s_09850324");
extern const char availableText[] __asm__("s_09850360");
extern const char notAvailableText[] __asm__("s_0985036c");
extern const char requestedTypeFormat[] __asm__("s_0985037c");
extern const char destinationAreaFormat[] __asm__("s_09850394");
extern const char dash[] __asm__("s_098503cc");
extern const char noCodeText[] __asm__("s_098503d0");

void CGSNavCtrl::reset(const char *lastDestinationsName)
{
    m_lastDestinationsName = lastDestinationsName;
    updateDestinationState(6);
    updateBusy(0);
    GSNavCallback callback = 0;
    updateCallback(callback);
}

void CGSNavCtrl::onTimer(int state)
{
    CHBTrace trace(&traceInfo);
    switch (state) {
    case 0:
        updateDestinationState(6);
        break;
    case 1:
        if (requestType() == 5)
            updateDestinationState(2);
        else
            updateDestinationState(5);
        trace.info(timeoutText);
        break;
    default:
        updateDestinationState(2);
        break;
    }
}

void CGSNavCtrl::onDestinationSet()
{
    CHBTrace trace(&traceInfo);
    trace.info(destinationSetText);
    if (m_destinationLocation && m_destinationResult != 1) {
        if (!m_destinationLocation->containsId(383)) {
            m_checkLocation.set(m_destinationLocation);
            m_checkLocationState.enter();
        } else {
            m_isLocationSet.set(1);
            *m_location.location() = *m_destinationLocation;
            updateLocation(m_location.location());
            selectToken(m_setDestination.command()->id());
            trace.info(setDestinationResultFormat, requestType(), m_destinationName.c_str(), m_destinationResult, m_destinationReason);
            sendSetDestinationResult(m_destinationName, m_destinationResult, m_destinationReason);
        }
    } else {
        m_isLocationSet.set(0);
        m_checkLocation.set(m_location.location());
        m_checkLocationState.enter();
    }
}

void CGSNavCtrl::onPoiAttributeSet(int token)
{
    CHBTrace trace(&traceInfo);
    trace.info(poiAttributeSetText);
    switch (m_poiAttributeResult) {
    case 4:
        trace.info(setPoiAttributeResultFormat, requestType(), 4);
        updateDestinationState(2);
        selectToken(token);
        sendSetPoiAttributeResult(m_poiAttributeResult);
        break;
    case 2:
        trace.info(copySessionText);
        if (m_poiInfoTimer) {
            m_poiInfoTimer->setMode(1);
            m_checkLocation.set(m_poiAttributeLocation);
            m_poiInfoTimer->setMode(2);
            m_checkPoiAttributeState.enter(token);
            m_poiInfoTimer->start();
        }
        break;
    default:
        m_isLocationSet.set(0);
        *m_location.location() = *m_poiAttributeLocation;
        updateLocation(m_location.location());
        if (m_poiInfoTimer) {
            m_poiInfoTimer->setMode(1);
            m_clearPoiAttribute.notify();
            m_poiInfoTimer->setMode(2);
            m_clearPoiAttributeState.enter(token);
            m_poiInfoTimer->start();
        } else {
            responseSP_setPoiAttributeResult(token);
        }
        break;
    }
}

void CGSNavCtrl::responseSP_getDestinationResult(const int &criterion)
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(1);
    CNavLocationEntry entry;
    bool isFound = m_location.location()->get(criterion, entry);
    trace.info(getDestinationResultFormat, requestType(), isFound, entry.getValue().c_str(), m_destinationOptions.c_str());
    sendGetDestinationResult(isFound ? 0 : 2, entry.getValue(), m_destinationOptions);
    trace.info(requestedTypeFormat, isFound ? availableText : notAvailableText);
}

void CGSNavCtrl::responseSP_getDestinationAreaResult()
{
    CHBTrace trace(&traceInfo);
    updateDestinationState(6);
    m_isLocationSet.set(1);
    selectToken(m_locationMode.command()->id());
    CNavLocationEntry entry;
    bool isFound = m_location.location()->get(279, entry);
    trace.info(destinationAreaFormat, requestType(), entry.getValue().c_str());
    if (isFound) {
        CHBString value = entry.getValue();
        CHBStringIterator at = value.find(dash);
        if (at != value.end())
            sendGetDestinationAreaResult(value.left(at));
        else
            sendGetDestinationAreaResult(value);
        return;
    }
    trace.info(noCodeText);
    sendGetDestinationAreaResult(emptyText);
}
