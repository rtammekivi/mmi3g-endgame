/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSGSActiveHMIStubC2Ev=0x08dcd4c8 _ZN9CGSNavHMIC1Ei=0x08db79f8 _ZTV9CGSNavHMI=0x0984f7b4 _ZN16CGSNavHmiCommandC1Ei=0x08db79bc _ZN16CGSNavHmiTriggerC1Ev=0x08db7068 _ZN18CGSNavHmiAttributeC1Ev=0x08db70b0 _ZN22CGSNavHmiListReferenceC1Ev=0x08db70e8 _ZN27CGSNavHmiSelectionReferenceC1Ev=0x08db710c _ZN22CGSNavHmiModeReferenceC1Ev=0x08db7130 _ZN14CGSNavHmiStateC1Ev=0x08db7154 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGSNavHMI.h"

extern const CHBTraceInfo traceInfo __asm__("d_09d0f9ac");
extern const char skipText[] __asm__("s_0984f82c");
extern const char continueText[] __asm__("s_0984f83c");
extern const char referencesText[] __asm__("s_0984f9bc");
extern const GSNavHmiCallback referencesCallback __asm__("d_0984f9d8");
extern const GSNavHmiSkipCallback skipListCallback __asm__("d_0984f9e0");
extern const GSNavHmiSkipCallback skipSelectionCallback __asm__("d_0984f9e8");
extern const GSNavHmiSkipCallback skipTextCallback __asm__("d_0984f9f0");
extern const GSNavHmiSkipCallback skipInvalidCallback __asm__("d_0984f9f8");
extern const GSNavHmiCallback continueListCallback __asm__("d_0984fa00");
extern const GSNavHmiCallback continueInputCallback __asm__("d_0984fa08");
extern const GSNavHmiCallback continueSelectionCallback __asm__("d_0984fa10");
extern const GSNavHmiCallback continueTextCallback __asm__("d_0984fa18");
extern const GSNavHmiCallback continueInvalidCallback __asm__("d_0984fa20");

CGSNavHMI::CGSNavHMI(int id)
    : m_referencesCommand(id), m_list(0), m_selection(0), m_mode(0), m_index(0)
{
    m_referencesCommand.connect(this, referencesCallback, 0, 0);
    m_skipHandlers[0].m_callback = skipListCallback;
    m_skipHandlers[1].m_callback = 0;
    m_skipHandlers[2].m_callback = skipSelectionCallback;
    m_skipHandlers[3].m_callback = skipTextCallback;
    m_skipHandlers[4].m_callback = skipInvalidCallback;
    m_continueHandlers[0].m_callback = continueListCallback;
    m_continueHandlers[1].m_callback = continueInputCallback;
    m_continueHandlers[2].m_callback = continueSelectionCallback;
    m_continueHandlers[3].m_callback = continueTextCallback;
    m_continueHandlers[4].m_callback = continueInvalidCallback;
}

void CGSNavHMI::onReferencesAvailable()
{
    CHBTrace trace(&traceInfo);
    trace.info(referencesText);
    m_list = m_listReference.get()->m_first;
    m_selection = m_selectionReference.get()->m_first;
    m_mode = m_modeReference.get()->m_first;
}

void CGSNavHMI::requestSkip(const int &mode, int steps)
{
    CHBTrace trace(&traceInfo);
    trace.info(skipText);
    if (mode <= 4 && m_skipHandlers[mode].m_raw.m_entry) {
        typedef void (*Function)(char *, int);
        (m_skipHandlers[mode].m_raw.m_entry & 1
             ? *(Function *)(*(char **)((char *)this + m_skipHandlers[mode].m_raw.m_delta) + m_skipHandlers[mode].m_raw.m_entry - 1)
             : (Function)m_skipHandlers[mode].m_raw.m_entry)((char *)this + m_skipHandlers[mode].m_raw.m_delta, steps);
    }
}

void CGSNavHMI::requestContinue(const int &mode)
{
    CHBTrace trace(&traceInfo);
    trace.info(continueText);
    if (mode <= 4 && m_continueHandlers[mode].m_raw.m_entry) {
        typedef void (*Function)(char *);
        (m_continueHandlers[mode].m_raw.m_entry & 1
             ? *(Function *)(*(char **)((char *)this + m_continueHandlers[mode].m_raw.m_delta) + m_continueHandlers[mode].m_raw.m_entry - 1)
             : (Function)m_continueHandlers[mode].m_raw.m_entry)((char *)this + m_continueHandlers[mode].m_raw.m_delta);
    }
}
