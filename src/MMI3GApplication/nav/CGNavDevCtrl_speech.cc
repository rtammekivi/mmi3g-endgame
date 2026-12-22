/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN16CGNavDevSignpostC1Ev=0x08340e70 _ZN16CGNavDevSignpostD1Ev=0x08052a70 _ZN16CGNavDevTextListC1Ei=0x0806c468 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_requestSDSGetListInfoCalledLdInfoIdOpt[] __asm__("s_098442b8");
extern const char s_requestSDSPrepareListFileCalledLdPath[] __asm__("s_098434e0");
extern const char s_format[] __asm__("s_09843514");
extern const char s_requestSDSReleaseListFileCalledFilename[] __asm__("s_098434b0");
extern const char s_requestSDSTranslateListCalledFromToOpt[] __asm__("s_098443b0");
extern const char s_inputList[] __asm__("s_098443f0");
extern const char s_requestSOGetVicinityDescriptionCalledLdUseSignpostOpt0x[] __asm__("s_09844408");
extern const CHBTraceInfo traceInterfaceSGNavSDSIn __asm__("d_09d0f65c");
extern const CHBTraceInfo traceInterfaceSGNavSOIn __asm__("d_09d0f650");

void CGNavDevCtrl::requestSDS_GetListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options)
{
    CHBTrace trace(&traceInterfaceSGNavSDSIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestSDSGetListInfoCalledLdInfoIdOpt, location.toString().c_str(), infoId.c_str(), options.c_str());
    if (isReady() && m_speech)
        m_speech->getListInfo(location, infoId, options);
    else
        responseSDS_GetListInfoResult(1, CGNavDevTextList(0));
}

void CGNavDevCtrl::requestSDS_PrepareListFile(const CNavLocation &location, const CHBString &path)
{
    CHBTrace trace(&traceInterfaceSGNavSDSIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestSDSPrepareListFileCalledLdPath, location.toString().c_str(), path.c_str());
    if (isReady() && m_speech)
        m_speech->prepareListFile(location, path);
    else
        responseSDS_PrepareListFileResult(1, s_format);
}

void CGNavDevCtrl::requestSDS_ReleaseListFile(const CHBString &fileName)
{
    CHBTrace trace(&traceInterfaceSGNavSDSIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestSDSReleaseListFileCalledFilename, fileName.c_str());
    if (isReady() && m_speech)
        m_speech->releaseListFile(fileName);
    else
        responseSDS_ReleaseListFileResult(1);
}

void CGNavDevCtrl::requestSDS_TranslateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options)
{
    CHBTrace trace(&traceInterfaceSGNavSDSIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestSDSTranslateListCalledFromToOpt, from.c_str(), to.c_str(), options.c_str());
    for (int i = 0; i < texts.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_inputList, i, texts.at(i).c_str());
    }
    if (isReady() && m_speech)
        m_speech->translateList(texts, from, to, options);
    else
        responseSDS_TranslateListResult(1, CGNavDevTextList(0));
}

void CGNavDevCtrl::requestSO_GetVicinityDescription(const CNavLocation &location, const int &useSignpost, const int &options)
{
    CHBTrace trace(&traceInterfaceSGNavSOIn);
    if (trace.isEnabled(64))
        trace.debug(s_requestSOGetVicinityDescriptionCalledLdUseSignpostOpt0x, location.toString().c_str(), useSignpost, options);
    int requestHandle = detachRequest();
    if (isReady() && m_speech)
        m_speechOutput->getVicinityDescription(location, useSignpost, options, requestHandle);
    else {
        CNavLocation current;
        CGNavDevSignpost currentSignpost;
        CNavLocation next;
        CGNavDevSignpost nextSignpost;
        CNavLocation previous;
        CGNavDevSignpost previousSignpost;
        responseSO_GetVicinityDescriptionResult(1, current, currentSignpost, next, nextSignpost, previous, previousSignpost, requestHandle);
    }
}
