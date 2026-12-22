/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CDABTunerPresCtrl.h"

extern const CHBTraceInfo tracePrintSeekServiceMode __asm__("d_09d00574");
extern const char msgSeekServiceMode[] __asm__("s_09694754");
extern const char textUndefined[] __asm__("s_09694724");
extern const char textAutoUp[] __asm__("s_09694730");
extern const char textAutoDown[] __asm__("s_09694738");
extern const char textScanUp[] __asm__("s_09694744");
extern const char textUnknown[] __asm__("s_0969474c");
extern const CHBTraceInfo tracePrintEnsemble __asm__("d_09d005e0");
extern const char msgEnsemble[] __asm__("s_096948ac");
extern const CHBTraceInfo tracePrintService __asm__("d_09d005d4");
extern const char msgService[] __asm__("s_096948d0");
extern const CHBTraceInfo tracePrintComponent __asm__("d_09d005c8");
extern const char msgComponent[] __asm__("s_096948f8");

void CDABTunerPresCtrl::printSeekServiceModeDsi(const char *text, int mode)
{
    CHBTrace trace(&tracePrintSeekServiceMode);
    trace.info(msgSeekServiceMode, text,
               mode == SEEKSERVICEMODE_UNDEFINED   ? textUndefined
               : mode == SEEKSERVICEMODE_AUTO_UP   ? textAutoUp
               : mode == SEEKSERVICEMODE_AUTO_DOWN ? textAutoDown
               : mode == SEEKSERVICEMODE_SCAN_UP   ? textScanUp
                                                   : textUnknown);
}

void CDABTunerPresCtrl::printEnsemble(int index, const CDABEnsemble &ensemble)
{
    CHBTrace trace(&tracePrintEnsemble);
    if (trace.isEnabled(64))
        trace.debug(msgEnsemble, index, ensemble.getId(), ensemble.getEcc(), ensemble.getLabel().c_str(),
                    ensemble.getShortLabel().c_str(), ensemble.getLabelMask());
}

void CDABTunerPresCtrl::printService(int index, const CDABService &service)
{
    CHBTrace trace(&tracePrintService);
    if (trace.isEnabled(64))
        trace.debug(msgService, index, service.getId(), service.getEcc(), service.getSid(), service.getLabel().c_str(),
                    service.getShortLabel().c_str(), service.getLabelMask());
}

void CDABTunerPresCtrl::printComponent(int index, const CDABComponent &component)
{
    CHBTrace trace(&tracePrintComponent);
    if (trace.isEnabled(64))
        trace.debug(msgComponent, index, component.getId(), component.getEcc(), component.getSid(), component.getScidi(),
                    component.getLabel().c_str());
}
