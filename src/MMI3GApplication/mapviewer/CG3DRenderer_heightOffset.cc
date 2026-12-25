/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/lwt -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceHeightOffset __asm__("d_09d8a010");
extern const char textFlatOffset[] __asm__("s_09a0a888");
extern const char textWrongHeight[] __asm__("s_09a0a8a0");
extern const char textZoomedHeight[] __asm__("s_09a0a8d8");
extern const char textHeightScale[] __asm__("s_09a0a904");
extern const char textDifference[] __asm__("s_09a0a918");

float CG3DRenderer::heightOffset(float &height, float &tunnelHeight)
{
    CHBTrace trace(&traceHeightOffset);
    const int &isLevel = m_isFlat;
    if (isLevel) {
        trace.info(textFlatOffset);
        return 0;
    }
    int ok = 0;
    tunnelHeight = 0;
    if (m_styles && m_tunnels) {
        const SGGlobePosition &position = m_styles->m_position;
        float direction = m_styles->m_direction;
        int isFound = m_tunnels->findHeight(tunnelHeight, position.x(), position.y(), direction, m_viewScale);
        if (isFound && tunnelHeight == 0 && !isFlat()) {
            trace.info(textWrongHeight);
            tunnelHeight = m_tunnelHeight * heightScale();
        }
        if (isFound && m_styles->isZooming()) {
            trace.info(textZoomedHeight);
            tunnelHeight = m_tunnelHeight * heightScale();
            ok = 1;
        } else if (isFound) {
            ok = 1;
        }
    }
    if (!ok)
        return 0;
    height = 0;
    if (m_styles) {
        SGGlobeVector position(m_styles->m_position.x(), m_styles->m_position.y());
        if (heightAt(height, position) != 1)
            height = 0;
    }
    height *= heightScale();
    trace.info(textHeightScale, heightScale());
    m_tunnelHeight = tunnelHeight / heightScale();
    trace.info(textDifference, height, tunnelHeight, height - tunnelHeight);
    return tunnelHeight - height;
}
