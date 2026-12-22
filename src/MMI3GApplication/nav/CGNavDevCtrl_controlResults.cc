/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_setDISKRequestTo[] __asm__("s_09842664");
extern const char s_diskRequestNone[] __asm__("s_09842610");
extern const char s_diskRequestSoft[] __asm__("s_09842624");
extern const char s_diskRequestHard[] __asm__("s_09842638");
extern const char s_unknownDiskRequest[] __asm__("s_0984264c");
extern const char s_responseETCCountryAbbreviationResultResultCodeAbbreviationHa[] __asm__("s_09842c04");
extern const char s_responseETCCountrySetAbbreviationResultResultCodeAbbreviatio[] __asm__("s_09842c58");
extern const char s_responseGDTVisibilityResultRCSegId[] __asm__("s_09842d04");
extern const char s_responseGDTImportResultRCRh[] __asm__("s_09842d34");
extern const char s_setLANGAvailableLangSpeakerSize[] __asm__("s_098444a8");
extern const char s_format[] __asm__("s_098444d0");
extern const char s_responseResponseETCGetCriteriaTranslationResultCodeAllFound[] __asm__("s_09844714");
extern const char s_isValidDestination[] __asm__("s_0984475c");
extern const char s_format2[] __asm__("s_09843514");
extern const char s_format3[] __asm__("s_09844770");
extern const char s_elementCrit0x[] __asm__("s_09844774");
extern const CHBTraceInfo traceInterfaceSGNavDISKOut __asm__("d_09d0f62c");
extern const CHBTraceInfo traceInterfaceSGNavETCOut __asm__("d_09d0f620");
extern const CHBTraceInfo traceInterfaceSGNavGDTOut __asm__("d_09d0f614");
extern const CHBTraceInfo traceInterfaceSGNavLANGOut __asm__("d_09d0f608");

void CGNavDevCtrl::setDISK_Request(const int &request)
{
    CHBTrace trace(&traceInterfaceSGNavDISKOut);
    if (trace.isEnabled(64))
        trace.debug(s_setDISKRequestTo, request == 0 ? s_diskRequestNone : request == 1 ? s_diskRequestSoft : request == 2 ? s_diskRequestHard : s_unknownDiskRequest, request);
    CGNavDevStub::setDISK_Request(request);
}

void CGNavDevCtrl::responseETC_CountryAbbreviationResult(const int &result, const CHBString &abbreviation, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavETCOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseETCCountryAbbreviationResultResultCodeAbbreviationHa, navResultName(result), abbreviation.c_str(), requestHandle);
    selectRequest(requestHandle);
    CGNavDevStub::responseETC_CountryAbbreviationResult(result, abbreviation);
}

void CGNavDevCtrl::responseETC_CountrySetAbbreviationResult(const int &result, const CHBString &abbreviation, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavETCOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseETCCountrySetAbbreviationResultResultCodeAbbreviatio, navResultName(result), abbreviation.c_str(), requestHandle);
    selectRequest(requestHandle);
    CGNavDevStub::responseETC_CountrySetAbbreviationResult(result, abbreviation);
}

void CGNavDevCtrl::responseGDT_VisibilityResult(const int &result, const CGNavDevSegmentId &segmentId)
{
    CHBTrace trace(&traceInterfaceSGNavGDTOut);
    CHBString text;
    if (trace.isEnabled(64))
        trace.debug(s_responseGDTVisibilityResultRCSegId, result, segmentId.toString().c_str());
    CGNavDevStub::responseGDT_VisibilityResult(result, segmentId);
}

void CGNavDevCtrl::responseGDT_ImportResult(const int &result, const int &routeHandle, const CHBString &name)
{
    CHBTrace trace(&traceInterfaceSGNavGDTOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseGDTImportResultRCRh, result, routeHandle, name.c_str());
    CGNavDevStub::responseGDT_ImportResult(result, routeHandle, CHBString(name.c_str()));
}

void CGNavDevCtrl::setLANG_AvailableLangSpeaker(const CGNavDevSpeakers &speakers)
{
    CHBTrace trace(&traceInterfaceSGNavLANGOut);
    if (trace.isEnabled(64))
        trace.debug(s_setLANGAvailableLangSpeakerSize, speakers.count());
    for (int i = 0; i < speakers.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, i, speakers.at(i).toString().c_str());
    }
    CGNavDevStub::setLANG_AvailableLangSpeaker(speakers);
}

void CGNavDevCtrl::responseETC_getCriteriaTranslation(const int &result, const CGNavDevValues &values, const int &isComplete)
{
    CHBTrace trace(&traceInterfaceSGNavETCOut);
    if (trace.isEnabled(64))
        trace.debug(s_responseResponseETCGetCriteriaTranslationResultCodeAllFound, navResultName(result), isComplete);
    for (int i = 0; i < values.count(); i++) {
        if (trace.isEnabled(64)) {
            const char *name = values.at(i).m_name.c_str();
            const CGNavDevValue &value = values.at(i);
            const char *navigable = values.at(i).m_isNavigable ? s_isValidDestination : s_format2;
            const char *detail = values.at(i).m_hasDetail ? s_format3 : s_format2;
            trace.debug(s_elementCrit0x, i, name, value.m_criterion, navigable, detail);
        }
    }
    CGNavDevStub::responseETC_getCriteriaTranslation(result, values, isComplete);
}

void CGNavDevCtrl::enqueueCommand(CGNavDevCommand &command, int queue)
{
    switch (queue) {
    case 0:
        if (m_commandQueue)
            m_commandQueue->addCommand(command);
        break;
    case 3:
        if (m_slowCommandQueue)
            m_slowCommandQueue->addCommand(command);
        break;
    case 1:
        if (m_spellerQueue)
            m_spellerQueue->addCommand(command);
        break;
    case 2:
        if (m_routeTreeQueue)
            m_routeTreeQueue->addCommand(command);
        break;
    }
}
