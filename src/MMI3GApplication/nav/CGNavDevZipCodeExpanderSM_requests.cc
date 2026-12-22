/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN20CGNavDevValueListGetC1EP25CGNavDevValueListListener=0x08da426c _ZN25CGNavDevZipCodeExpanderSMC1EP12CGNavDevCtrli=0x08d911c4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV25CGNavDevZipCodeExpanderSM=0x09848d08 */
#include "CGNavDevCtrl.h"
#include "CGNavDevZipCodeExpanderSM.h"

extern const char s_cGNavDevZipCodeExpanderSM[] __asm__("s_09848ed0");
extern const char s_receivedStartExpansionLd[] __asm__("s_09848e6c");
extern const char s_format[] __asm__("s_09848dc8");
extern const char s_requestTownListLd[] __asm__("s_09848e8c");
extern const char s_ignoredStartExpansionAlreadyRunning[] __asm__("s_09848ea8");
extern const char s_receivedErrorInValueListGet[] __asm__("s_09848e18");
extern const char s_receivedProcessValueListGetErrorInInvalidState[] __asm__("s_09848e38");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_09848d84");
extern const char s_sDisconnected[] __asm__("s_09848dcc");
extern const char s_sIdle[] __asm__("s_09848ddc");
extern const char s_sGetTownList[] __asm__("s_09848de4");
extern const char s_sGetStreetList[] __asm__("s_09848df4");
extern const CHBTraceInfo traceNavigationTopicZipCodeExpander __asm__("d_09d0f7d0");

CGNavDevZipCodeExpanderSM::CGNavDevZipCodeExpanderSM(CGNavDevCtrl *controller, int usesStreets)
    : CGNavDevMachine(s_cGNavDevZipCodeExpanderSM, controller), m_valueListGet(this), m_isTownUnique(0), m_isStreetUnique(0), m_isNavigable(0), m_usesStreets(usesStreets)
{
}

void CGNavDevZipCodeExpanderSM::expandZipCode(const CNavLocation &location)
{
    CHBTrace trace(&traceNavigationTopicZipCodeExpander);
    if (trace.isEnabled(64))
        trace.debug(s_receivedStartExpansionLd, location.toString().c_str());
    if (state() == STATE_IDLE) {
        m_isTownUnique = 0;
        m_isStreetUnique = 0;
        m_isNavigable = 0;
        m_street = s_format;
        m_town = s_format;
        m_location = location;
        CNavLocation reduced(m_location);
        reduced.setTown(CHBString());
        if (trace.isEnabled(64))
            trace.debug(s_requestTownListLd, reduced.toString().c_str());
        m_valueListGet.set(reduced, 1, 1, 20);
        controller()->enqueueCommand(m_valueListGet, 0);
        setState(STATE_GETTING_TOWN_LIST);
    } else {
        trace.warning(s_ignoredStartExpansionAlreadyRunning);
    }
}

void CGNavDevZipCodeExpanderSM::processValueListGetError(CGNavDevValueListGet *)
{
    CHBTrace trace(&traceNavigationTopicZipCodeExpander);
    if (state() == STATE_GETTING_TOWN_LIST || state() == STATE_GETTING_STREET_LIST) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedErrorInValueListGet);
        {
            CNavLocation location;
            controller()->responseLI_ExpandZipCodeResult(2, location, 0, 0, 0);
        }
        setState(STATE_IDLE);
        return;
    }
    trace.error(s_receivedProcessValueListGetErrorInInvalidState);
}

void CGNavDevZipCodeExpanderSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicZipCodeExpander);
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

const char *CGNavDevZipCodeExpanderSM::stateName() const
{
    const char *name;
    switch (state()) {
    default:
        name = s_format;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_GETTING_TOWN_LIST:
        name = s_sGetTownList;
        break;
    case STATE_GETTING_STREET_LIST:
        name = s_sGetStreetList;
        break;
    }
    return name;
}
