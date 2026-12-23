/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGGRTileJobListD1Ev=0x092b23e4 _ZN15CGGRTileJobListC1Ev=0x092b21ec */
#include "CGGRTileRenderer.h"

extern const CHBTraceInfo traceDraw __asm__("d_09d890b8");

void CGGRTileRenderer::draw(CGGRDrawContext *context, CGGRTileOverlay *overlay, int isMarked, CGGRTileSource *source)
{
    CHBTrace trace(&traceDraw);
    CGGRTileJobList jobs;
    if (source)
        drawOverlay(context, source, overlay, isMarked, &jobs);
    collectJobs(jobs);
    while (!m_jobs.isEmpty()) {
        drawNextJobs();
        drawLayers(context);
    }
    for (int i = 0; i < jobs.count(); i++)
        delete jobs[i];
}
