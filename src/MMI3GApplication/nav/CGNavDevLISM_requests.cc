/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN17CGNavDevDetailGetC1EP23CGNavDevCommandListener=0x08d8e7ac _ZN17CGNavDevDetailGetD1Ev=0x08d8e734 _ZN20CGNavDevTransformGetC1EP25CGNavDevTransformListener=0x08da480c _ZN20CGNavDevTransformGetD1Ev=0x08da4794 _ZN20CGNavDevValueListGetC1EP25CGNavDevValueListListener=0x08da426c _ZN20CGNavDevValueListGetD1Ev=0x08da41e0 _ZN21CGNavDevValueCountGetC1EP26CGNavDevValueCountListener=0x08da36d4 _ZN21CGNavDevValueCountGetD1Ev=0x08da366c _ZN21CGNavDevValueSpellGetC1EP26CGNavDevValueSpellListener=0x08da3c5c _ZN21CGNavDevValueSpellGetD1Ev=0x08da3be0 _ZN28CGNavDevSelectionCriteriaGetC1EP33CGNavDevSelectionCriteriaListener=0x08da2f64 _ZN28CGNavDevSelectionCriteriaGetD1Ev=0x08da2ee8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_requestGetValueCountCalledLd[] __asm__("s_0984b3f4");
extern const char s_queued[] __asm__("s_0984b35c");
extern const char s_call[] __asm__("s_0984b324");
extern const char s_requestGetSpellerDataCalledLdHandle[] __asm__("s_0984b32c");
extern const char s_requestGetAvailableSelectionCriteriaCalledLd[] __asm__("s_0984b368");
extern const char s_requestGetDetailsCalledLd[] __asm__("s_0984b39c");
extern const char s_requestGetLocationDescriptionTransformCalledLd[] __asm__("s_0984b3bc");
extern const char s_format[] __asm__("s_0984b2fc");
extern const char s_format2[] __asm__("s_0984b300");
extern const char s_format3[] __asm__("s_0984b314");
extern const char s_queued2[] __asm__("s_0984b318");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");

void CGNavDevLISM::getValueCount(const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestGetValueCountCalledLd, location.toString().c_str());
    CGNavDevLISM *machine = this;
    CGNavDevValueCountListener *listener = machine;
    CGNavDevValueCountGet command(listener);
    command.setLocation(location);
    command.setRequestHandle(requestHandle);
    if (m_valueCountGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_countQueue.append(command);
    } else {
        m_valueCountGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_valueCountGet.toString().c_str());
        controller()->enqueueCommand(m_valueCountGet, 0);
    }
}

void CGNavDevLISM::getSpellerData(const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestGetSpellerDataCalledLdHandle, location.toString().c_str(), requestHandle);
    CGNavDevLISM *machine = this;
    CGNavDevValueSpellListener *listener = machine;
    CGNavDevValueSpellGet command(listener);
    command.setLocation(location);
    command.setRequestHandle(requestHandle);
    if (m_valueSpellGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_spellQueue.append(command);
    } else {
        m_valueSpellGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_valueSpellGet.toString().c_str());
        controller()->enqueueCommand(m_valueSpellGet, 1);
    }
}

void CGNavDevLISM::getAvailableSelectionCriteria(const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestGetAvailableSelectionCriteriaCalledLd, location.toString().c_str());
    CGNavDevLISM *machine = this;
    CGNavDevSelectionCriteriaListener *listener = machine;
    CGNavDevSelectionCriteriaGet command(listener);
    command.setLocation(location);
    command.setRequestHandle(requestHandle);
    if (m_selectionCriteriaGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_criteriaQueue.append(command);
    } else {
        m_selectionCriteriaGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_selectionCriteriaGet.toString().c_str());
        controller()->enqueueCommand(m_selectionCriteriaGet, 0);
    }
}

void CGNavDevLISM::getDetails(const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestGetDetailsCalledLd, location.toString().c_str());
    CGNavDevLISM *machine = this;
    CGNavDevCommandListener *listener = machine;
    CGNavDevDetailGet command(listener);
    command.setLocation(location);
    command.setRequestHandle(requestHandle);
    if (m_detailGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_detailQueue.append(command);
    } else {
        m_detailGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_detailGet.toString().c_str());
        controller()->enqueueCommand(m_detailGet, 0);
    }
}

void CGNavDevLISM::transformLocation(const CNavLocation &location, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_requestGetLocationDescriptionTransformCalledLd, location.toString().c_str());
    CGNavDevLISM *machine = this;
    CGNavDevTransformListener *listener = machine;
    CGNavDevTransformGet command(listener);
    command.setLocation(location);
    command.setRequestHandle(requestHandle);
    if (m_transformGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued, command.toString().c_str());
        m_transformQueue.append(command);
    } else {
        m_transformGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_transformGet.toString().c_str());
        controller()->enqueueCommand(m_transformGet, 0);
    }
}

void CGNavDevLISM::getValueList(const CNavLocation &location, const int &nextPage, const int &sortOrder, const int &additionalInfo, const int &matchForReduction, const CHBString &details, const int &maximum, int requestHandle)
{
    CHBTrace trace(&traceNavigationTopicLI);
    CNavLocation request(location);
    CHBString criteria;
    if (!additionalInfo)
        criteria.format(s_format, NAV_LD_DETAIL);
    else
    criteria.format(s_format2, NAV_LD_DETAIL, NAV_LD_GEO_POS, NAV_LD_RADIUS, 0x103, 0x107, 0x500);
    if (!details.isEmpty()) {
        criteria.append(CHBString(s_format3));
        criteria.append(details);
    }
    request.set(0x10b, criteria);
    unsigned char options = 0;
    if (!nextPage)
        options = 0x40;
    if (matchForReduction)
        options |= 0x80;
    CGNavDevLISM *machine = this;
    CGNavDevValueListListener *listener = machine;
    CGNavDevValueListGet command(listener);
    command.set(request, options, sortOrder ? 0x80 : 1, maximum);
    command.setRequestHandle(requestHandle);
    if (m_valueListGet.m_isActive) {
        if (trace.isEnabled(64))
            trace.debug(s_queued2, command.toString().c_str());
        m_listQueue.append(command);
    } else {
        m_valueListGet = command;
        if (trace.isEnabled(64))
            trace.debug(s_call, m_valueListGet.toString().c_str());
        controller()->enqueueCommand(m_valueListGet, 0);
    }
}
