/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGSNavCtrl.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9b8");
extern const char getFileStatusResultFormat[] __asm__("s_0984ff90");
extern const char getFileResultFormat[] __asm__("s_098501c0");
extern const char fileInfoResultFormat[] __asm__("s_098501ec");
extern const char setDestinationResultFormat[] __asm__("s_09850214");
extern const char destinationClearText[] __asm__("s_0985024c");
extern const char setPoiAttributeResultFormat[] __asm__("s_09850260");
extern const char modeInfoResultFormat[] __asm__("s_098502bc");
extern const char setDestinationInvalidFormat[] __asm__("s_098502ec");
extern const char destinationNavigableFormat[] __asm__("s_098503e0");
extern const char getPoiInfoText[] __asm__("s_09850418");
extern const char emptyText[] __asm__("s_0984ff04");

void CGSNavCtrl::responseSP_getFileStatusResult(CNavCommand *command)
{
    CHBTrace trace(&traceInfo);
    if (command)
        command->execute();
    trace.info(getFileStatusResultFormat, requestType(), m_statusName.c_str(), m_status, m_statusText.c_str(), m_statusType);
    selectToken(m_fileStatusState.id());
    sendGetFileStatusResult(m_statusName, m_status, m_statusText, m_statusType);
}

void CGSNavCtrl::responseSP_getFileResult(int token)
{
    CHBTrace trace(&traceInfo);
    trace.info(getFileResultFormat, requestType(), m_fileName.c_str());
    selectToken(token);
    sendGetFileResult(m_fileName);
    updateFileState(0);
}

void CGSNavCtrl::responseSP_getFileInfoResult()
{
    CHBTrace trace(&traceInfo);
    trace.info(fileInfoResultFormat, requestType(), m_infoName.c_str(), m_infoResult);
    selectToken(m_fileInfo.command()->id());
    sendGetFileInfoResult(m_infoName, int(m_infoResult));
}

void CGSNavCtrl::responseSP_setDestinationResult()
{
    CHBTrace trace(&traceInfo);
    trace.info(setDestinationResultFormat, requestType(), m_destinationName.c_str(), m_destinationResult, m_destinationReason);
    m_isLocationSet.set(0);
    updateLocation(m_location.location());
    selectToken(m_setDestination.command()->id());
    sendSetDestinationResult(m_destinationName, m_destinationResult, m_destinationReason);
}

void CGSNavCtrl::onDestinationClear()
{
    CHBTrace trace(&traceInfo);
    trace.info(destinationClearText);
    m_isLocationSet.set(0);
    updateLocation(m_location.location());
    selectToken(m_clearDestination.command()->id());
    sendSetDestinationResult(emptyText, 0, 0);
}

void CGSNavCtrl::responseSP_setPoiAttributeResult(int token)
{
    CHBTrace trace(&traceInfo);
    trace.info(setPoiAttributeResultFormat, requestType(), m_poiAttributeResult);
    selectToken(token);
    sendSetPoiAttributeResult(m_poiAttributeResult);
}

void CGSNavCtrl::onPoiAttributeCleared(int token)
{
    CHBTrace trace(&traceInfo);
    m_isLocationSet.set(0);
    updateLocation(m_location.location());
    selectToken(token);
    if (m_navigableResult.result() == 1) {
        trace.info(setPoiAttributeResultFormat, requestType(), 2);
        sendSetPoiAttributeResult(2);
    } else {
        trace.info(setPoiAttributeResultFormat, requestType(), 0);
        sendSetPoiAttributeResult(0);
    }
}

void CGSNavCtrl::responsePOI_ModeInfoResult()
{
    CHBTrace trace(&traceInfo);
    trace.info(modeInfoResultFormat, requestType(), m_poiModeInfo);
    m_isLocationSet.set(1);
    *m_location.location() = m_poiLocation;
    updateDestinationState(6);
    sendPoiModeInfoResult(m_poiModeInfo);
}

void CGSNavCtrl::responseSP_setDestinationInvalid()
{
    CHBTrace trace(&traceInfo);
    trace.info(setDestinationInvalidFormat, requestType(), 2, 0);
    m_isLocationSet.set(0);
    *m_location.location() = *m_defaultLocation;
    updateLocation(m_location.location());
    selectToken(m_destinationId.command()->id());
    sendSetDestinationResult(emptyText, 2, 0);
}

void CGSNavCtrl::responseSP_DestinationNaviableResult()
{
    CHBTrace trace(&traceInfo);
    trace.info(destinationNavigableFormat, requestType(), m_navigableResult.result());
    selectToken(m_locationMode.command()->id());
    sendDestinationNavigableResult(m_navigableResult.result());
}

void CGSNavCtrl::onGetPoiInfo()
{
    CHBTrace trace(&traceInfo);
    trace.info(getPoiInfoText);
    if (requestType() != 6) {
        m_poiModeInfo = 0;
        responsePOI_ModeInfoResult();
    } else if (m_poiInfoTimer) {
        m_poiInfoTimer->setMode(1);
        m_poiInfo.notify();
        m_poiInfoTimer->setMode(2);
        m_poiInfoState.enter();
        m_poiInfoTimer->start();
    }
}
