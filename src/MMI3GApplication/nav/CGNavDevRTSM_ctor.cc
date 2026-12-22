/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN11CGNavRTNode12removeChildsEv=0x08d87c70 _ZN11CGSegmentIdC1Ev=0x081b030c _ZN11CGSegmentIdD1Ev=0x081b0388 _ZN12CGNavDevRTSMC1EP12CGNavDevCtrlP22CGNavDevRouteTreeOwner=0x08d70aa8 _ZN12CGNavDevRTSMC1ERK9CHBStringP12CGNavDevCtrl=0x08d70974 _ZN14CGRouteSegmentC1Ev=0x0833b408 _ZN14CGRouteSegmentD1Ev=0x0833b30c _ZN15CGNavDevMachineC2ERK9CHBStringP12CGNavDevCtrl=0x08d847d8 _ZN16CGNavDevByteListC1Ev=0x08085636 _ZN16CGNavRTContainerC1Ei=0x08d878a8 _ZN16CGNavRTContainerC1Ev=0x08d87860 _ZN16CNavSectionInfosC1Ev=0x08e37294 _ZN20CGNavDevSegmentQueueC1Ev=0x08d28e28 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CGNavDevRTSM=0x0983dd34 */
#include "CGNavDevRTSM.h"

extern const char s_cGNavDevRTSM[] __asm__("s_0983eac4");
extern const char s_iNITVARSCALLED[] __asm__("s_0983ea98");
extern const CHBTraceInfo traceTopicRTMain __asm__("d_09d0f4ec");

CGNavDevRTSM::CGNavDevRTSM(const CHBString &name, CGNavDevCtrl *controller)
    : CGNavDevMachine(name, controller), m_1a0(0), m_1a4(0), m_298(0), m_30c(-1), m_480(0), m_484(0), m_specialRoot(1), m_614(0), m_618(0), m_78c(0), m_790(0), m_794(0), m_798(0), m_79c(0), m_7a0(2)
{
    CHBTrace trace(&traceTopicRTMain);
    initializeVariables();
}

CGNavDevRTSM::CGNavDevRTSM(CGNavDevCtrl *controller, CGNavDevRouteTreeOwner *owner)
    : CGNavDevMachine(s_cGNavDevRTSM, controller), m_1a0(0), m_1a4(0), m_298(0), m_30c(-1), m_480(0), m_484(0), m_specialRoot(1), m_614(0), m_618(0), m_78c(0), m_790(0), m_794(0), m_798(0), m_79c(0), m_7a0(2), m_owner(owner)
{
    CHBTrace trace(&traceTopicRTMain);
    initializeVariables();
}

void CGNavDevRTSM::initializeVariables()
{
    CHBTrace trace(&traceTopicRTMain);
    if (trace.isEnabled(64))
        trace.debug(s_iNITVARSCALLED);
    m_root.removeChilds();
    m_1a0 = 0;
    m_1a4 = 0;
    m_298 = 0;
    m_29c = CGSegmentId();
    m_2b0 = CGSegmentId();
    m_updatedSegmentId = CGSegmentId();
    m_changedSegments.clear();
    m_30c = -1;
    m_310 = CGRouteSegment();
    m_480 = 0;
    m_484 = 0;
    m_614 = 0;
    m_618 = 0;
    m_61c = CGRouteSegment();
    m_78c = 0;
    m_790 = 0;
    m_794 = 0;
    m_798 = 0;
    m_79c = 0;
    m_7a0 = 2;
    observe(0xf70, 0);
    observe(0xf71, 0);
    observe(0xf72, 0);
    observe(0x23c, 0);
}
