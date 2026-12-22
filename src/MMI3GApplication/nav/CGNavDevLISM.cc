/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CGNavDevLISMC1EP12CGNavDevCtrl=0x08d9927c _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN17CGNavDevDetailGetC1EP23CGNavDevCommandListener=0x08d8e7ac _ZN20CGNavDevTransformGetC1EP25CGNavDevTransformListener=0x08da480c _ZN20CGNavDevValueListGetC1EP25CGNavDevValueListListener=0x08da426c _ZN21CGNavDevValueCountGetC1EP26CGNavDevValueCountListener=0x08da36d4 _ZN21CGNavDevValueSpellGetC1EP26CGNavDevValueSpellListener=0x08da3c5c _ZN28CGNavDevSelectionCriteriaGetC1EP33CGNavDevSelectionCriteriaListener=0x08da2f64 _ZN7CHBListI17CGNavDevDetailGetEC1Ev=0x08d991bc _ZN7CHBListI20CGNavDevTransformGetEC1Ev=0x08d9921c _ZN7CHBListI20CGNavDevValueListGetEC1Ev=0x08d991dc _ZN7CHBListI21CGNavDevValueCountGetEC1Ev=0x08d9923c _ZN7CHBListI21CGNavDevValueSpellGetEC1Ev=0x08d991fc _ZN7CHBListI28CGNavDevSelectionCriteriaGetEC1Ev=0x08d9925c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CGNavDevLISM=0x0984ab10 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_cGNavDevLISM[] __asm__("s_0984af30");
extern const char s_state[] __asm__("s_0984aec0");
extern const char s_connected[] __asm__("s_0984ae44");
extern const char s_disconnected[] __asm__("s_0984ae50");
extern const char s_valueList[] __asm__("s_0984ae60");
extern const char s_format[] __asm__("s_0984ae6c");
extern const char s_valueCount[] __asm__("s_0984ae70");
extern const char s_spellerData[] __asm__("s_0984ae7c");
extern const char s_availableSelectionCriteria[] __asm__("s_0984ae8c");
extern const char s_details[] __asm__("s_0984aea8");
extern const char s_transform[] __asm__("s_0984aeb4");
extern const char s_lICancelQueuedRequestsClearInternalQueues[] __asm__("s_0984b17c");
extern const char s_lIClearMDetailQue[] __asm__("s_0984b1b0");
extern const char s_lIClearMListQue[] __asm__("s_0984b1c8");
extern const char s_lIClearMSpellQue[] __asm__("s_0984b1e0");
extern const char s_lIClearMTransformQue[] __asm__("s_0984b1f8");
extern const char s_lIClearMCountQue[] __asm__("s_0984b214");
extern const char s_lIClearMCriteriaQue[] __asm__("s_0984b22c");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");

CGNavDevLISM::CGNavDevLISM(CGNavDevCtrl *controller)
    : CGNavDevMachine(s_cGNavDevLISM, controller), m_44(0), m_detailGet(self()), m_valueListGet(self()), m_valueSpellGet(self()), m_transformGet(self()), m_valueCountGet(self()), m_selectionCriteriaGet(self()), m_bestMatchHandle(0), m_bestMatchPlusHandle(0)
{
}

CHBString CGNavDevLISM::stateText() const
{
    CHBString text;
    text.format(s_state, name().c_str(), (state() & (1 << STATE_CONNECTED)) ? s_connected : s_disconnected, (((unsigned)state() >> STATE_GETTING_VALUE_LIST) & 1) ? s_valueList : s_format, (((unsigned)state() >> STATE_GETTING_VALUE_COUNT) & 1) ? s_valueCount : s_format, (((unsigned)state() >> STATE_GETTING_SPELLER_DATA) & 1) ? s_spellerData : s_format, (((unsigned)state() >> STATE_GETTING_SELECTION_CRITERIA) & 1) ? s_availableSelectionCriteria : s_format, (((unsigned)state() >> STATE_GETTING_DETAILS) & 1) ? s_details : s_format, (((unsigned)state() >> STATE_TRANSFORMING) & 1) ? s_transform : s_format);
    return text;
}

void CGNavDevLISM::cancelQueuedRequests()
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_lICancelQueuedRequestsClearInternalQueues);
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMDetailQue);
    while (m_detailQueue.count() > 0) {
        CGNavDevDetailGet *command = &m_detailQueue[0];
        processDetailGetError(command);
        m_detailQueue.remove(0, 0);
    }
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMListQue);
    while (m_listQueue.count() > 0) {
        CGNavDevValueListGet *command = &m_listQueue[0];
        processValueListGetError(command);
        m_listQueue.remove(0, 0);
    }
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMSpellQue);
    while (m_spellQueue.count() > 0) {
        CGNavDevValueSpellGet *command = &m_spellQueue[0];
        processValueSpellGetError(command);
        m_spellQueue.remove(0, 0);
    }
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMTransformQue);
    while (m_transformQueue.count() > 0) {
        CGNavDevTransformGet *command = &m_transformQueue[0];
        processTransformGetError(command);
        m_transformQueue.remove(0, 0);
    }
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMCountQue);
    while (m_countQueue.count() > 0) {
        CGNavDevValueCountGet *command = &m_countQueue[0];
        processValueCountGetError(command);
        m_countQueue.remove(0, 0);
    }
    if (trace.isEnabled(64))
        trace.debug(s_lIClearMCriteriaQue);
    while (m_criteriaQueue.count() > 0) {
        CGNavDevSelectionCriteriaGet *command = &m_criteriaQueue[0];
        processSelectionCriteriaGetError(command);
        m_criteriaQueue.remove(0, 0);
    }
}
