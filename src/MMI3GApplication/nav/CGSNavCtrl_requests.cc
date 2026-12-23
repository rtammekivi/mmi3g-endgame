/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sscanf=0x0804b4d8 _ZN10CNavGeoPosC1ERKiS1_=0x080c0750 _ZN10CNavGeoPosD1Ev=0x0834043a _ZN10CNavIdListC1ERKS_=0x0831b288 _ZN10CNavIdListC1Ev=0x08099b5c _ZN10CNavIdListD1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */

#include "CGSNavCtrl.h"

extern "C" int sscanf(const char *text, const char *format, ...);

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9c4");
extern const char muteFormat[] __asm__("s_0984fdbc");
extern const char setStrategyFormat[] __asm__("s_0984fde0");
extern const char getLastDestinationsFileFormat[] __asm__("s_0984fe90");
extern const char setDestinationIDFormat[] __asm__("s_0984ff1c");
extern const char unsignedFormat[] __asm__("s_0984ff48");
extern const char getDestinationFormat[] __asm__("s_0984ff4c");
extern const char protocolViolationText[] __asm__("s_0984ff78");
extern const char fileInfoFormat[] __asm__("s_09850020");
extern const char lastDestinationsFileInfoFormat[] __asm__("s_09850048");
extern const char setContextFormat[] __asm__("s_098500f0");
extern const char setLocationFormat[] __asm__("s_09850130");
extern const char intFormat[] __asm__("s_0985015c");
extern const char setPoiAttributeFormat[] __asm__("s_09850184");
extern const char setPoiStrategyFormat[] __asm__("s_098504f4");
extern const char emptyText[] __asm__("s_0984ff04");

void CGSNavCtrl::requestSP_mute(const int &isUnmuted, const int &channel)
{
    CHBTrace trace(&traceInfo);
    trace.info(muteFormat, isUnmuted, channel);
    if (isUnmuted == 0)
        m_mute.set(channel);
    else
        m_mute.set(0);
    updateDestinationState(6);
}

void CGSNavCtrl::requestSP_setStrategy(const int &strategy)
{
    CHBTrace trace(&traceInfo);
    trace.info(setStrategyFormat, strategy);
    if (strategy == 2) {
        m_clearLocation.notify();
        m_clearLocationState.enter();
    } else {
        m_strategy.set(m_strategies[strategy]);
    }
}

void CGSNavCtrl::requestSP_getLastDestinationsFile(const CHBString &name, const CHBString &options, const CHBString &format)
{
    CHBTrace trace(&traceInfo);
    trace.info(getLastDestinationsFileFormat, name.c_str(), options.c_str(), format.c_str());
    m_statusCommand = m_fileStatus.command();
    int token = createToken();
    m_lastDestinationsFile.command()->setId(token);
    m_lastDestinationsFile.set(m_lastDestinationsName, format, options);
    m_lastDestinationsState.enter(m_lastDestinationsFile.command()->id());
}

void CGSNavCtrl::requestSP_setDestinationID(const CHBString &id)
{
    CHBTrace trace(&traceInfo);
    trace.info(setDestinationIDFormat, id.c_str());
    unsigned destinationId = 0;
    sscanf(id.c_str(), unsignedFormat, &destinationId);
    int token = createToken();
    m_destinationId.command()->setId(token);
    m_destinationId.set(destinationId);
    m_destinationIdState.enter();
}

void CGSNavCtrl::requestSP_getDestination(const int &type, const CHBString &options)
{
    CHBTrace trace(&traceInfo);
    trace.info(getDestinationFormat, type, options.c_str());
    if (type == 256) {
        updateDestinationState(2);
        sendGetDestinationResult(2, emptyText, emptyText);
        trace.info(protocolViolationText);
        return;
    }
    m_destinationText.set(type, options);
    m_getDestinationState.enterGetDestination(type);
}

void CGSNavCtrl::requestSP_FileInfo(const int &type, const CHBString &name)
{
    CHBTrace trace(&traceInfo);
    trace.info(fileInfoFormat, type, name.c_str());
    int token = createToken();
    m_fileInfoType.command()->setId(token);
    m_fileInfoType.set(type);
    m_fileInfoState.enterGetFileInfo(m_fileInfoType.command()->id(), name);
}

void CGSNavCtrl::requestSP_LastDestinationsFileInfo(const CHBString &name)
{
    CHBTrace trace(&traceInfo);
    trace.info(lastDestinationsFileInfoFormat, name.c_str());
    int token = createToken();
    m_lastDestinationsFileInfo.command()->setId(token);
    m_lastDestinationsFileInfo.notify();
    m_fileInfoState.enterGetFileInfo(m_lastDestinationsFileInfo.command()->id(), name);
}

void CGSNavCtrl::requestPOI_setContext(const int &type, const CHBString &context)
{
    CHBTrace trace(&traceInfo);
    trace.info(setContextFormat, type, context.c_str());
    m_context.set(type, context);
}

void CGSNavCtrl::requestPOI_setLocation(const int &type, const CHBString &location)
{
    CHBTrace trace(&traceInfo);
    trace.info(setLocationFormat, type, location.c_str());
    m_isLocationSet.set(1);
    m_poiLocation = *m_location.location();
    switch (type) {
    case 0:
        m_clearLocation.notify();
        break;
    case 1:
        m_locationMode.set(1, -1);
        break;
    case 2: {
        int id = 0;
        sscanf(location.c_str(), intFormat, &id);
        m_locationMode.set(4, id);
        break;
    }
    case 3: {
        m_isLocationSet.set(0);
        CNavGeoPos position(1000000, 1000000);
        m_location.location()->clear();
        m_location.location()->set(124, position);
        break;
    }
    }
}

void CGSNavCtrl::requestSP_setPoiAttribute(const int &handle, const CHBString &text, const unsigned char &value)
{
    CHBTrace trace(&traceInfo);
    trace.info(setPoiAttributeFormat, handle, text.c_str(), value);
    int token = createToken();
    m_poiAttribute.command()->setId(token);
    m_poiAttribute.set(value, handle, text);
    m_poiAttributeState.enter(m_poiAttribute.command()->id());
}

void CGSNavCtrl::requestPOI_setStrategy(const int &strategy)
{
    CHBTrace trace(&traceInfo);
    trace.info(setPoiStrategyFormat, strategy);
    CNavIdList ids;
    m_poiStrategy.set(m_poiStrategies[strategy], ids);
}
