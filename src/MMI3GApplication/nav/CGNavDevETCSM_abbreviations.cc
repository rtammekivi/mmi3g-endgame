/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN20CGNavDevAbbreviationC1Ev=0x08d9cd6c _ZN20CGNavDevAbbreviationD1Ev=0x08d9cd84 _ZN27CGNavDevAbbreviationRequestC1ERKS_=0x08d9c92c _ZN27CGNavDevAbbreviationRequestD1Ev=0x08d9c978 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevETCSM.h"

extern const char s_enteringProcessAbbreviationRequestInCache[] __asm__("s_0984b824");
extern const char s_returnTrue[] __asm__("s_0984b854");
extern const char s_returnFalse[] __asm__("s_0984b860");
extern const char s_enteringProcessAbbreviationRequest[] __asm__("s_0984ba1c");
extern const char s_processCountryAbbreviation[] __asm__("s_0984ba44");
extern const char s_processCountrySetAbbreviation[] __asm__("s_0984ba64");
extern const char s_enteringProcessAbbreviationRequestQueue[] __asm__("s_0984bb54");
extern const char s_removingRequestFromQueue[] __asm__("s_0984bb80");
extern const char s_removeRequestAndStartProcessing[] __asm__("s_0984bba0");
extern const char s_mGetAbbreviationRequestVectorSize[] __asm__("s_0984bbc4");
extern const char s_anDetailGetForAnAbbreviationRequestIsRunningWaitForCompletet[] __asm__("s_0984bbec");
extern const char s_receivedDetailGetErrorCountryAbbreviation[] __asm__("s_0984bc3c");
extern const char s_format[] __asm__("s_0984bc6c");
extern const char s_receivedDetailGetErrorCountrySetAbbreviation[] __asm__("s_0984bc70");
extern const char s_unexpectedCallOfCGNavDevETCSMProcessDetailGetError[] __asm__("s_0984bca4");
extern const char s_receivedResultOfDetailGetLd[] __asm__("s_0984be64");
extern const char s_unexpectedCallOfCGNavDevETCSMProcessDetailGet[] __asm__("s_0984be8c");
extern const CHBTraceInfo traceNavigationTopicETC __asm__("d_09d0f83c");

int CGNavDevETCSM::processRequestInCache(const CGNavDevAbbreviationRequest &request)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringProcessAbbreviationRequestInCache);
    if (!request.m_country.isEmpty()) {
        for (int i = 0; i < m_abbreviations.count(); i++) {
            if (m_abbreviations[i].m_name == request.m_country) {
                const CHBString &abbreviation = m_abbreviations[i].m_abbreviation;
                controller()->responseETC_CountryAbbreviationResult(0, abbreviation, request.m_requestHandle);
                if (trace.isEnabled(64))
                    trace.debug(s_returnTrue);
                return 1;
            }
        }
    } else {
        for (int i = 0; i < m_abbreviations.count(); i++) {
            if (m_abbreviations[i].m_name == request.m_countrySet) {
                const CHBString &abbreviation = m_abbreviations[i].m_abbreviation;
                controller()->responseETC_CountryAbbreviationResult(0, abbreviation, request.m_requestHandle);
                if (trace.isEnabled(64))
                    trace.debug(s_returnTrue);
                return 1;
            }
        }
    }
    if (trace.isEnabled(64))
        trace.debug(s_returnFalse);
    return 0;
}

void CGNavDevETCSM::processRequest(const CGNavDevAbbreviationRequest &request)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringProcessAbbreviationRequest);
    if (!request.m_country.isEmpty()) {
        if (trace.isEnabled(64))
            trace.debug(s_processCountryAbbreviation);
        m_country = request.m_country;
        setState(state() | (1 << STATE_GETTING_COUNTRY));
        CNavLocation location;
        if (m_usesCountrySet == 1)
            location.set(0x107, CHBString());
        location.set(1, m_country);
        m_countryGet.setLocation(location);
        controller()->enqueueCommand(m_countryGet, 0);
        m_request = request;
    } else {
        if (trace.isEnabled(64))
            trace.debug(s_processCountrySetAbbreviation);
        m_countrySet = request.m_countrySet;
        setState(state() | (1 << STATE_GETTING_COUNTRY_SET));
        CNavLocation location;
        location.set(0x107, CHBString());
        location.set(0x10f, m_countrySet);
        m_countrySetGet.setLocation(location);
        controller()->enqueueCommand(m_countrySetGet, 0);
        m_request = request;
    }
}

void CGNavDevETCSM::processRequestQueue()
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (trace.isEnabled(64))
        trace.debug(s_enteringProcessAbbreviationRequestQueue);
    for (int i = 0; i < m_requests.count(); i++) {
        if (processRequestInCache(m_requests[i])) {
            if (trace.isEnabled(64))
                trace.debug(s_removingRequestFromQueue, i);
            m_requests.remove(i, i);
            i--;
        }
    }
    if (m_requests.count() != 0) {
        if (!m_countryGet.m_isActive && !m_countrySetGet.m_isActive) {
            if (trace.isEnabled(64))
                trace.debug(s_removeRequestAndStartProcessing);
            trace.info(s_mGetAbbreviationRequestVectorSize, m_requests.count());
            CGNavDevAbbreviationRequest request(m_requests[0]);
            m_requests.remove(0, 0);
            trace.info(s_mGetAbbreviationRequestVectorSize, m_requests.count());
            processRequest(request);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_anDetailGetForAnAbbreviationRequestIsRunningWaitForCompletet);
        }
    }
}

void CGNavDevETCSM::processDetailGetError(CGNavDevDetailGet *command)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (((unsigned)state() >> STATE_GETTING_COUNTRY) & 1 && command == &m_countryGet) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedDetailGetErrorCountryAbbreviation);
        controller()->responseETC_CountryAbbreviationResult(2, s_format, m_request.m_requestHandle);
        setState(state() & ~(1 << STATE_GETTING_COUNTRY));
        processRequestQueue();
        return;
    }
    if (((unsigned)state() >> STATE_GETTING_COUNTRY_SET) & 1 && command == &m_countrySetGet) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedDetailGetErrorCountrySetAbbreviation);
        controller()->responseETC_CountrySetAbbreviationResult(2, s_format, m_request.m_requestHandle);
        setState(state() & ~(1 << STATE_GETTING_COUNTRY_SET));
        processRequestQueue();
        return;
    }
    trace.warning(s_unexpectedCallOfCGNavDevETCSMProcessDetailGetError);
}

void CGNavDevETCSM::processDetailGet(CGNavDevDetailGet *command)
{
    CHBTrace trace(&traceNavigationTopicETC);
    if (((unsigned)state() >> STATE_GETTING_COUNTRY) & 1 && command == &m_countryGet) {
        CNavLocation location;
        location = command->CGNavDevDetailGet::location();
        if (trace.isEnabled(64))
            trace.debug(s_receivedResultOfDetailGetLd, location.toString().c_str());
        CGNavDevAbbreviation abbreviation;
        abbreviation.m_name = m_country;
        if (location.getText(0x107, abbreviation.m_abbreviation) && !abbreviation.m_abbreviation.isEmpty())
            m_abbreviations.append(abbreviation);
        controller()->responseETC_CountryAbbreviationResult(0, abbreviation.m_abbreviation, m_request.m_requestHandle);
        setState(state() & ~(1 << STATE_GETTING_COUNTRY));
        return;
    }
    if (((unsigned)state() >> STATE_GETTING_COUNTRY_SET) & 1 && command == &m_countrySetGet) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedResultOfDetailGetLd, command->CGNavDevDetailGet::location().toString().c_str());
        CNavLocation location;
        location = command->CGNavDevDetailGet::location();
        CGNavDevAbbreviation abbreviation;
        abbreviation.m_name = m_countrySet;
        if (location.getText(0x107, abbreviation.m_abbreviation) && !abbreviation.m_abbreviation.isEmpty())
            m_abbreviations.append(abbreviation);
        controller()->responseETC_CountrySetAbbreviationResult(0, abbreviation.m_abbreviation, m_request.m_requestHandle);
        setState(state() & ~(1 << STATE_GETTING_COUNTRY_SET));
        return;
    }
    trace.warning(s_unexpectedCallOfCGNavDevETCSMProcessDetailGet);
}
