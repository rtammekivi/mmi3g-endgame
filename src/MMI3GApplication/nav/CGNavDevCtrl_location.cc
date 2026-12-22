/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN14CGNavDevValuesC1Ev=0x08106ef0 _ZN14CGNavDevValuesD1Ev=0x08100ca8 _ZN15CGNavDevIntListC1Ev=0x08073e7c _ZN15CGNavDevIntListD1Ev=0x0804d504 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestLICheckLastLocationDescriptorCalledLd[] __asm__("s_09843b00");
extern const char s_requestLIExpandZipCodeCalledLd[] __asm__("s_09844220");
extern const char s_requestLIGetValueCountCalledLd[] __asm__("s_09843ad8");
extern const char s_requestLIGetSpellerDataCalledLd[] __asm__("s_09843ab0");
extern const char s_format[] __asm__("s_09843514");
extern const char s_requestLIGetAvailableSelectionCriteriaCalledLd[] __asm__("s_098440b4");
extern const char s_requestLIGetDetailsCalledLd[] __asm__("s_098441fc");
extern const char s_requestLIGetLocationDescriptionTransformCalledLd[] __asm__("s_098441c4");
extern const char s_requestLIGetValueListCalledLdBOrderAddInfoMatchForReductionD[] __asm__("s_098446a8");
extern const CHBTraceInfo traceInterfaceSGNavLIIn __asm__("d_09d0f68c");

void CGNavDevCtrl::requestLI_CheckLastLocationDescriptor(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLICheckLastLocationDescriptorCalledLd, location.toString().c_str());
    if (isReady() && m_lastDescriptor)
        m_lastDescriptor->checkLastLocationDescriptor(location);
    else
        responseLI_CheckLastLocationDescriptorResult(0);
}

void CGNavDevCtrl::requestLI_ExpandZipCode(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIExpandZipCodeCalledLd, location.toString().c_str());
    if (isReady() && m_locationInput)
        m_zipCodeExpander->expandZipCode(location);
    else {
        CNavLocation empty;
        responseLI_ExpandZipCodeResult(1, empty, 0, 0, 0);
    }
}

void CGNavDevCtrl::requestLI_GetValueCount(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetValueCountCalledLd, location.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->getValueCount(location, requestHandle);
    else
        responseLI_GetValueCountResult(1, 0, requestHandle);
}

void CGNavDevCtrl::requestLI_GetSpellerData(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetSpellerDataCalledLd, location.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->getSpellerData(location, requestHandle);
    else
        responseLI_GetSpellerDataResult(1, s_format, s_format, 0, requestHandle);
}

void CGNavDevCtrl::requestLI_GetAvailableSelectionCriteria(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetAvailableSelectionCriteriaCalledLd, location.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->getAvailableSelectionCriteria(location, requestHandle);
    else
        responseLI_GetAvailableSelectionCriteriaResult(1, CGNavDevIntList(), requestHandle);
}

void CGNavDevCtrl::requestLI_GetDetails(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetDetailsCalledLd, location.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->getDetails(location, requestHandle);
    else {
        CNavLocation empty;
        responseLI_GetDetailsResult(1, empty, requestHandle);
    }
}

void CGNavDevCtrl::requestLI_GetLocationDescriptionTransform(const CNavLocation &location)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetLocationDescriptionTransformCalledLd, location.toString().c_str());
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->transformLocation(location, requestHandle);
    else {
        CNavLocation empty;
        responseLI_GetLocationDescriptionTransformResult(1, empty, requestHandle);
    }
}

void CGNavDevCtrl::requestLI_GetValueList(const CNavLocation &location, const int &nextPage, const int &sortOrder, const int &additionalInfo, const int &matchForReduction, const CHBString &details, const int &maximum)
{
    CHBTrace trace(&traceInterfaceSGNavLIIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestLIGetValueListCalledLdBOrderAddInfoMatchForReductionD, location.toString().c_str(), nextPage, sortOrder, additionalInfo, matchForReduction, details.c_str(), maximum);
    int requestHandle = detachRequest();
    if (isReady() && m_locationInput)
        m_locationInput->getValueList(location, nextPage, sortOrder, additionalInfo, matchForReduction, details, maximum, requestHandle);
    else
        responseLI_GetValueListResult(1, CGNavDevValues(), 0, 0, requestHandle);
}
