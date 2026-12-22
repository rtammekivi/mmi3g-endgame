/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CNavGeoPosC1ERKiS1_=0x080c0750 _ZN13CGNavDevETCSMC1EP12CGNavDevCtrli=0x08d9d590 _ZN14CGNavDevValuesC1Ev=0x08106ef0 _ZN15CGNavDevIntListC1Ev=0x08073e7c _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN17CGNavDevDetailGetC1EP23CGNavDevCommandListener=0x08d8e7ac _ZN20CGNavDevValueListGetC1EP25CGNavDevValueListListener=0x08da426c _ZN27CGNavDevAbbreviationRequestC1Ev=0x08d9c960 _ZN7CHBListI20CGNavDevAbbreviationEC1Ev=0x08d9cdac _ZN7CHBListI27CGNavDevAbbreviationRequestEC1Ev=0x08d9c9a0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV13CGNavDevETCSM=0x0984b530 */
#include "CGNavDevCtrl.h"
#include "CGNavDevETCSM.h"

extern const char s_cGNavDevETCSM[] __asm__("s_0984b814");
extern const char s_sDisconnected[] __asm__("s_0984b758");
extern const char s_sIdle[] __asm__("s_0984b768");
extern const char s_wrongState[] __asm__("s_0984b770");
extern const char s_state0xDemoModeActive[] __asm__("s_0984b780");
extern const char s_pendingAclineCommand[] __asm__("s_0984b7ac");
extern const char s_criteriaTranslationActive[] __asm__("s_0984b7d0");

CGNavDevETCSM::CGNavDevETCSM(CGNavDevCtrl *controller, int usesCountrySet)
    : CGNavDevMachine(s_cGNavDevETCSM, controller), m_usesCountrySet(usesCountrySet), m_isDemoModeOn(0), m_valueListGet(self()), m_isSorted(0), m_248(0), m_position(75000, 75000), m_commandHandle(-1), m_demoModeHandle(-1), m_countryGet(self()), m_countrySetGet(self())
{
}

const char *CGNavDevETCSM::stateName() const
{
    const char *name;
    switch (state() & 15) {
    case 0:
        name = s_sDisconnected;
        break;
    case 1:
        name = s_sIdle;
        break;
    default:
        name = s_wrongState;
        break;
    }
    return name;
}

CHBString CGNavDevETCSM::stateText() const
{
    CHBString text;
    text.format(s_state0xDemoModeActive, name().c_str(), stateName(), state(), m_isDemoModeOn);
    if (((unsigned)state() >> STATE_SETTING_DEMO_MODE) & 1) {
        CHBString extended;
        extended.format(s_pendingAclineCommand, text.c_str(), m_command.c_str());
        text = extended;
    }
    if (((unsigned)state() >> STATE_TRANSLATING_CRITERIA) & 1) {
        CHBString extended;
        extended.format(s_criteriaTranslationActive, text.c_str());
        text = extended;
    }
    return text;
}
