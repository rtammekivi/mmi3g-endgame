/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CNavTripStartC1Ev=0x08e3a9fc _ZN13CNavTripStartD1Ev=0x08e3aab0 _ZN16CGNavDevTextListC1Ev=0x080642b0 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevSDSSM.h"

extern const char s_getListInfoCalledLdInfoidListListopt[] __asm__("s_09849518");
extern const char s_ignoredGetListInfoAlreadyPending[] __asm__("s_09849554");
extern const char s_prepareListFileCalledLdPath[] __asm__("s_0984957c");
extern const char s_ignoredPrepareListFileAlreadyPending[] __asm__("s_098495a4");
extern const char s_releaseListFileCalledFilename[] __asm__("s_098495d0");
extern const char s_ignoredReleaseListFileAlreadyPending[] __asm__("s_098495f4");
extern const char s_translateListCalledFromToOpt[] __asm__("s_0984976c");
extern const char s_ignoredTranslateListAlreadyPending[] __asm__("s_098497a0");
extern const char s_state[] __asm__("s_09849668");
extern const char s_sPrepareListFile[] __asm__("s_0984963c");
extern const char s_format[] __asm__("s_09849650");
extern const char s_sReleaseListFile[] __asm__("s_09849654");
extern const CHBTraceInfo traceNavigationTopicSDS __asm__("d_09d0f7e8");

void CGNavDevSDSSM::getListInfo(const CNavLocation &location, const CHBString &infoId, const CHBString &options)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (trace.isEnabled(64))
        trace.debug(s_getListInfoCalledLdInfoidListListopt, location.toString().c_str(), infoId.c_str(), options.c_str());
    if (isInState(STATE_GETTING_LIST_INFO)) {
        trace.warning(s_ignoredGetListInfoAlreadyPending);
        return;
    }
    observe(0xf22, 1);
    CNavTripStart start;
    start = navTripStart(start, location);
    controller()->notifications().getListInfo(start, infoId, options);
    setState(state() | (1 << STATE_GETTING_LIST_INFO));
}

void CGNavDevSDSSM::prepareListFile(const CNavLocation &location, const CHBString &path)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (trace.isEnabled(64))
        trace.debug(s_prepareListFileCalledLdPath, location.toString().c_str(), path.c_str());
    if (isInState(STATE_PREPARING_LIST_FILE)) {
        trace.warning(s_ignoredPrepareListFileAlreadyPending);
        return;
    }
    observe(0xf20, 1);
    CNavTripStart start;
    start = navTripStart(start, location);
    controller()->notifications().prepareListFile(start, path);
    setState(state() | (1 << STATE_PREPARING_LIST_FILE));
}

void CGNavDevSDSSM::releaseListFile(const CHBString &fileName)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (trace.isEnabled(64))
        trace.debug(s_releaseListFileCalledFilename, fileName.c_str());
    if (isInState(STATE_RELEASING_LIST_FILE)) {
        trace.warning(s_ignoredReleaseListFileAlreadyPending);
        return;
    }
    observe(0xf21, 1);
    controller()->notifications().releaseListFile(fileName);
    setState(state() | (1 << STATE_RELEASING_LIST_FILE));
}

void CGNavDevSDSSM::translateList(const CGNavDevTextList &texts, const CHBString &from, const CHBString &to, const CHBString &options)
{
    CHBTrace trace(&traceNavigationTopicSDS);
    if (trace.isEnabled(64))
        trace.debug(s_translateListCalledFromToOpt, from.c_str(), to.c_str(), options.c_str());
    if (isInState(STATE_TRANSLATING_LIST)) {
        trace.warning(s_ignoredTranslateListAlreadyPending);
        return;
    }
    observe(0xf23, 1);
    CGNavDevTextList list;
    for (int i = 0; i < texts.count(); i++)
        list.append(texts.at(i));
    controller()->notifications().translateList(list, from, to, options);
    setState(state() | (1 << STATE_TRANSLATING_LIST));
}

CHBString CGNavDevSDSSM::stateText() const
{
    CHBString text;
    text.format(s_state, name().c_str(), stateName(), (((unsigned)state() >> STATE_PREPARING_LIST_FILE) & 1) ? s_sPrepareListFile : s_format, (((unsigned)state() >> STATE_RELEASING_LIST_FILE) & 1) ? s_sReleaseListFile : s_format, state());
    return text;
}
