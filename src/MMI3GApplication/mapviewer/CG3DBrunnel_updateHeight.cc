/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUpdateHeight __asm__("d_09d89a18");
extern const char textHeight[] __asm__("s_09a08960");
extern const char textCacheHeight[] __asm__("s_09a089a0");
extern const char textReplaceHeight[] __asm__("s_09a089c0");
extern const char textUpdateCache[] __asm__("s_09a089f0");
extern const char textKnotSet[] __asm__("s_09a08a1c");
extern const char textFindCached[] __asm__("s_09a08a40");
extern const char textFoundScale[] __asm__("s_09a08a84");
extern const char textNoCached[] __asm__("s_09a08ac8");

enum { NotFound = -1 };

void CG3DBrunnel::updateHeight(int knot, int zoom, int, float scale, CGBrunnelIndexList &found, CGBrunnelIndexList &missing)
{
    CHBTrace trace(&traceUpdateHeight);
    int isFound = 0;
    float height = m_routes[knot].m_position.z();
    if (m_heightSource) {
        SGBrunnelPlace place(m_routes[knot].m_position.x(), m_routes[knot].m_position.y());
        SGBrunnelNamingHint &hint = m_routes[knot].m_hint;
        isFound = m_heightSource->heightAt(place, height, hint);
    }
    trace.info(textHeight, m_routes[knot].m_position.x(), m_routes[knot].m_position.y(), isFound, height);
    if (isFound) {
        int index = m_routes[knot].m_last.indexOf(zoom);
        if (index == NotFound) {
            m_routes[knot].m_last.append(zoom);
            m_routes[knot].m_heights.append(height / scale);
            trace.info(textCacheHeight, zoom, height);
        } else {
            if (height == 0 && m_routes[knot].m_heights[index] != 0) {
                height = m_routes[knot].m_heights[index] * scale;
                trace.info(textReplaceHeight, height);
            }
            m_routes[knot].m_heights[index] = height / scale;
            trace.info(textUpdateCache, zoom, height);
        }
        m_routes[knot].m_position.m_z = height;
        trace.info(textKnotSet, m_routes[knot].m_position.x(), m_routes[knot].m_position.y(), m_routes[knot].m_position.z());
        m_routes[knot].m_isUpToDate = 1;
        found.append(knot);
        if (height == 0)
            m_isHeightMissing = 1;
    } else {
        int index = m_routes[knot].m_last.indexOf(zoom);
        trace.info(textFindCached, zoom, index);
        if (index != NotFound) {
            trace.info(textFoundScale, m_routes[knot].m_heights[index], m_routes[knot].m_heights[index] * scale);
            m_routes[knot].m_position.m_z = m_routes[knot].m_heights[index] * scale;
            found.append(knot);
            m_routes[knot].m_isUpToDate = 1;
        }
        if (!m_routes[knot].m_isUpToDate) {
            trace.info(textNoCached);
            missing.append(knot);
            if (m_routes[knot].m_position.m_z == 0)
                m_isHeightMissing = 1;
        }
    }
}
