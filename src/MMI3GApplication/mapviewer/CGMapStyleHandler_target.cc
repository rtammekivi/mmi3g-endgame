/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMapStyleHandler.h"
#include "CHBTrace.h"

extern const char s_099fb3f0[] __asm__("s_099fb3f0");
extern const char s_099fb404[] __asm__("s_099fb404");

extern const CHBTraceInfo traceTarget __asm__("d_09d854dc");

CGMapStyleTopTarget *CGMapStyleHandler::target(int type, unsigned number)
{
    CHBTrace trace(&traceTarget);
    trace.info(s_099fb3f0, type, number);
    CGMapStyleTopTarget *target;
    if (m_targetMode == TargetsAll) {
        target = m_finalTarget;
        if (type == CGMapStyleTopTarget::KindIntermediate) {
            if (m_intermediateTargets) {
                unsigned index = number;
                if (index >= m_intermediateTargetCount)
                    index = 0;
                if (m_intermediateTargets[index].isVisible())
                    target = &m_intermediateTargets[index];
            }
        }
    } else {
        target = 0;
        int isRouteTarget = type == CGMapStyleTopTarget::KindIntermediate || type == CGMapStyleTopTarget::KindFinal || type == KindHidden;
        if (isRouteTarget) {
            switch (m_targetMode) {
            case TargetsIntermediate:
                target = intermediateTarget(number);
                break;
            case TargetsByType:
                switch (type) {
                case CGMapStyleTopTarget::KindIntermediate:
                case KindHidden:
                    target = intermediateTarget(number);
                    break;
                case CGMapStyleTopTarget::KindFinal:
                    target = m_finalTarget;
                    break;
                }
                break;
            case TargetsByNumber:
                target = number ? intermediateTarget(number) : m_finalTarget;
                break;
            case TargetsFinalOnly:
                if (type == CGMapStyleTopTarget::KindFinal)
                    target = m_finalTarget;
                break;
            case TargetsFinal:
                target = m_finalTarget;
                break;
            case TargetsFixed:
                switch (type) {
                case CGMapStyleTopTarget::KindFinal:
                    target = m_finalTarget;
                    break;
                case CGMapStyleTopTarget::KindIntermediate:
                    target = intermediateTarget(1);
                    break;
                case KindHidden:
                    target = intermediateTarget(0);
                    break;
                }
                break;
            }
        }
        if (!target) {
            trace.warning(s_099fb404);
            target = m_finalTarget;
        }
    }
    if (type == CGMapStyleTopTarget::KindTop) {
        target = 0;
        if (m_topTargets) {
            if (number >= m_topTargetCount)
                number = 0;
            if (m_topTargets[number].isVisible())
                target = &m_topTargets[number];
        }
    } else if (type == CGMapStyleTopTarget::KindPreselect) {
        target = 0;
        if (m_preselectTargets) {
            if (number >= m_preselectTargetCount)
                number = 0;
            if (m_preselectTargets[number].isVisible())
                target = &m_preselectTargets[number];
        }
    }
    return target;
}
