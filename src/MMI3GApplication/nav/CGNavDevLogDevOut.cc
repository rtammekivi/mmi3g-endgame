/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c */
#include "CGNavDevLogDev.h"

extern const CHBTraceInfo traceMostNotifications __asm__("d_09d0f884");
extern const CHBTraceInfo traceLocationInput __asm__("d_09d0f878");
extern const CHBTraceInfo traceStatusControl __asm__("d_09d0f86c");
extern const CHBTraceInfo tracePositioning __asm__("d_09d0f860");

const char *metricSystemName(int metricSystem) __asm__("FUN_08d89dc0");
const char *stateOfOperationName(int state) __asm__("FUN_08d88e2c");

extern const char textMetricSystem[] __asm__("s_0984c550");
extern const char textStateOfOperation[] __asm__("s_0984c570");
extern const char textReleaseListFile[] __asm__("s_0984c5f0");
extern const char textACLine[] __asm__("s_0984c610");
extern const char textTranslateList[] __asm__("s_0984c688");
extern const char textVicinityDescription[] __asm__("s_0984c6d4");
extern const char textGetListInfo[] __asm__("s_0984c710");
extern const char textPrepareList[] __asm__("s_0984c74c");
extern const char textValueDetail[] __asm__("s_0984c7bc");
extern const char textValueSpell[] __asm__("s_0984c7ec");
extern const char textValueList[] __asm__("s_0984c818");
extern const char textValueCount[] __asm__("s_0984c874");
extern const char textTransform[] __asm__("s_0984c8b0");
extern const char textSelectionCriteria[] __asm__("s_0984c8ec");

enum { TRACE_DEBUG = 64 };

CHBString toString(const CNavSelectionCriteria &criteria)
{
    CNavLocation location;
    location = toLocation(location, criteria);
    return location.toString();
}

void CGNavDevLogDevOut::setMetricSystem(int metricSystem)
{
    CHBTrace trace(&traceMostNotifications);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textMetricSystem, metricSystemName(metricSystem), metricSystem);
    m_logDev->devices().most()->metricSystem()->set(metricSystem);
    m_logDev->devices().most()->metricSystem()->send();
    m_logDev->devices().most()->metricSystem()->startNotificationCheck();
}

void CGNavDevLogDevOut::setStateOfOperation(int state)
{
    CHBTrace trace(&traceMostNotifications);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textStateOfOperation, stateOfOperationName(state), state);
    m_logDev->devices().most()->stateOfOperation()->set(state);
    m_logDev->devices().most()->stateOfOperation()->send();
    m_logDev->devices().most()->stateOfOperation()->startNotificationCheck();
}

void CGNavDevLogDevOut::releaseListFile(const CHBString &name)
{
    CHBTrace trace(&traceMostNotifications);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReleaseListFile, name.c_str());
    CGNavMostListFile *listFile = m_logDev->devices().most()->listFile();
    listFile->set(name);
    listFile->send();
    listFile->startNotificationCheck();
}

int CGNavDevLogDevOut::requestACLine(int id, const CHBString &command)
{
    CHBTrace trace(&traceStatusControl);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textACLine, command.c_str());
    return m_logDev->devices().statusControl().requestACLine(id, command);
}

void CGNavDevLogDevOut::requestSDS_TranslateList(const CNavStringTable &list, const CHBString &from, const CHBString &to,
                                                 const CHBString &option)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textTranslateList, from.c_str(), to.c_str(), option.c_str());
    m_logDev->devices().locationInput().translateList(list, from, to, option);
}

void CGNavDevLogDevOut::requestPos_VicinityDescription(const CNavSelectionCriteria &criteria, int option)
{
    CHBTrace trace(&tracePositioning);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textVicinityDescription, toString(criteria).c_str(), option);
    m_logDev->devices().positioning().getVicinityDescription(criteria, option);
}

void CGNavDevLogDevOut::requestSDS_GetListInfo(const CNavSelectionCriteria &criteria, const CHBString &infoId,
                                               const CHBString &option)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textGetListInfo, toString(criteria).c_str(), infoId.c_str(), option.c_str());
    m_logDev->devices().locationInput().getListInfo(criteria, infoId, option);
}

void CGNavDevLogDevOut::requestSDS_PrepareList(const CNavSelectionCriteria &criteria, const CHBString &parameters)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textPrepareList, toString(criteria).c_str(), parameters.c_str());
    m_logDev->devices().locationInput().prepareList(criteria, parameters);
}

int CGNavDevLogDevOut::requestLI_ValueDetailGetStart(const CNavSelectionCriteria &criteria)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textValueDetail, toString(criteria).c_str());
    return m_logDev->devices().locationInput().startValueDetail(criteria);
}

int CGNavDevLogDevOut::requestLI_ValueSpellGetStart(const CNavSelectionCriteria &criteria)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textValueSpell, toString(criteria).c_str());
    return m_logDev->devices().locationInput().startValueSpell(criteria);
}

int CGNavDevLogDevOut::requestLI_ValueListGetStart(const CNavSelectionCriteria &criteria, const int &limit,
                                                   const unsigned char &getOption, const unsigned char &sortOption)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textValueList, toString(criteria).c_str(), limit, getOption, sortOption);
    return m_logDev->devices().locationInput().startValueList(criteria, limit, getOption, sortOption);
}

int CGNavDevLogDevOut::requestLI_ValueCountGetStart(const CNavSelectionCriteria &criteria, const int &limit)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textValueCount, toString(criteria).c_str(), limit);
    return m_logDev->devices().locationInput().startValueCount(criteria, limit);
}

int CGNavDevLogDevOut::requestLI_LocationDescriptionTransformStart(const CNavSelectionCriteria &criteria)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textTransform, toString(criteria).c_str());
    return m_logDev->devices().locationInput().startTransform(criteria);
}

int CGNavDevLogDevOut::requestLI_SelectionCriteriaStart(const CNavSelectionCriteria &criteria)
{
    CHBTrace trace(&traceLocationInput);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textSelectionCriteria, toString(criteria).c_str());
    return m_logDev->devices().locationInput().startSelectionCriteria(criteria);
}
