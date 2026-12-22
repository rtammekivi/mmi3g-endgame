/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationD1Ev=0x080ff20c _ZN14CGNavDevValuesC1Ev=0x08106ef0 _ZN14CGNavDevValuesD1Ev=0x08100ca8 _ZN15CGNavDevIntListC1Ev=0x08073e7c _ZN15CGNavDevIntListD1Ev=0x0804d504 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_receivedLIValueCountGetTheCountMoreValuesAvailable[] __asm__("s_0984ad00");
extern const char s_receivedResultOfSelectionCriteriaGet[] __asm__("s_0984ad68");
extern const char s_receivedErrorOnLISelectionCriteria[] __asm__("s_0984aedc");
extern const char s_receivedResultOfDetailGetLd[] __asm__("s_0984afa4");
extern const char s_receivedResultOfTransformGetLd[] __asm__("s_0984af60");
extern const char s_receivedLIValueSpellGetUniqueCharactersValidCharactersFullMa[] __asm__("s_0984ad94");
extern const char s_receivedErrorInLIValueSpellGetHandle[] __asm__("s_0984adf0");
extern const char s_processValueListGetHandle[] __asm__("s_0984ae20");
extern const char s_receivedErrorInLIValueListGetHandle[] __asm__("s_0984af04");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");

void CGNavDevLISM::processValueCountGet(CGNavDevValueCountGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIValueCountGetTheCountMoreValuesAvailable, command->result()->m_count, command->result()->m_hasMoreValues);
    controller()->responseLI_GetValueCountResult(0, command->result()->m_count, command->requestHandle());
}

void CGNavDevLISM::processSelectionCriteriaGet(CGNavDevSelectionCriteriaGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedResultOfSelectionCriteriaGet);
    controller()->responseLI_GetAvailableSelectionCriteriaResult(0, *command->result(), command->requestHandle());
}

void CGNavDevLISM::processSelectionCriteriaGetError(CGNavDevSelectionCriteriaGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedErrorOnLISelectionCriteria);
    controller()->responseLI_GetAvailableSelectionCriteriaResult(2, CGNavDevIntList(), command->requestHandle());
}

void CGNavDevLISM::processDetailGet(CGNavDevDetailGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedResultOfDetailGetLd, command->location().toString().c_str());
    CNavLocation location = command->location();
    controller()->responseLI_GetDetailsResult(0, location, command->requestHandle());
}

void CGNavDevLISM::processTransformGet(CGNavDevTransformGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedResultOfTransformGetLd, command->result().toString().c_str());
    CNavLocation location = command->result();
    controller()->responseLI_GetLocationDescriptionTransformResult(0, location, command->requestHandle());
}

void CGNavDevLISM::processValueSpellGet(CGNavDevValueSpellGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    CGNavDevSpellerData *data = command->result();
    if (trace.isEnabled(64))
        trace.debug(s_receivedLIValueSpellGetUniqueCharactersValidCharactersFullMa, data->m_uniqueCharacters.c_str(), data->m_validCharacters.c_str(), data->m_isFullMatch, command->requestHandle());
    controller()->responseLI_GetSpellerDataResult(0, data->m_validCharacters, data->m_uniqueCharacters, data->m_isFullMatch, command->requestHandle());
}

void CGNavDevLISM::processValueSpellGetError(CGNavDevValueSpellGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedErrorInLIValueSpellGetHandle, command->requestHandle());
    CHBString validCharacters;
    CHBString uniqueCharacters;
    controller()->responseLI_GetSpellerDataResult(2, validCharacters, uniqueCharacters, 0, command->requestHandle());
}

void CGNavDevLISM::processValueListGetEnd(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_processValueListGetHandle, command->valueListHandle());
    controller()->setLI_ValueListHandle(command->valueListHandle());
}

void CGNavDevLISM::processValueListGetError(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedErrorInLIValueListGetHandle, command->requestHandle());
    controller()->responseLI_GetValueListResult(2, CGNavDevValues(), 0, 0, command->requestHandle());
}
