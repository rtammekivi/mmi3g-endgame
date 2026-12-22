/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN16CGNavDevTextListC1Ev=0x080642b0 _ZN16CGNavDevTextListD1Ev=0x0804d4b0 _ZN17CGNavDevSegmentIdC1Ev=0x083397bc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

extern const char s_gDTDeleteCalledVectorSize[] __asm__("s_098440ec");
extern const char s_gDTDeleteHandle[] __asm__("s_09844114");
extern const char s_gDTVisibilityCalledSegIdVisi[] __asm__("s_09843bb0");
extern const char s_gDTImportCalled[] __asm__("s_09843b9c");
extern const CHBTraceInfo traceInterfaceSGNavGDTIn __asm__("d_09d0f6a4");

void CGNavDevCtrl::requestGDT_Delete(const CGNavDevIntList &handles)
{
    CHBTrace trace(&traceInterfaceSGNavGDTIn);
    if (trace.isEnabled(64))
        trace.debug(s_gDTDeleteCalledVectorSize, handles.count());
    for (int i = 0; i < handles.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_gDTDeleteHandle, handles.at(i));
    }
    if (isReady() && m_routeGuidance)
        m_routeGuidance->deleteTours(handles);
    else
        responseGDT_DeleteResult(1, CGNavDevTextList());
}

void CGNavDevCtrl::requestGDT_Visibility(const CGNavDevSegmentId &segmentId, const int &visibility)
{
    CHBTrace trace(&traceInterfaceSGNavGDTIn);
    if (trace.isEnabled(64))
        trace.debug(s_gDTVisibilityCalledSegIdVisi, segmentId.toString().c_str(), visibility);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->setTourVisibility(segmentId, visibility);
    else
        responseGDT_VisibilityResult(1, CGNavDevSegmentId());
}

void CGNavDevCtrl::requestGDT_Import()
{
    CHBTrace trace(&traceInterfaceSGNavGDTIn);
    if (trace.isEnabled(64))
        trace.debug(s_gDTImportCalled);
    if (isReady() && m_routeGuidance)
        m_routeGuidance->importTours();
    else
        responseGDT_ImportResult(1, 0, CHBString());
}
