/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
#include "CG3DBrunnelMgr.h"
#include "CHBTrace.h"

float absolute(float value) __asm__("FUN_08049f68");
float arcCosine(float value) __asm__("FUN_0804be78");

extern const CHBTraceInfo traceIsOnRoad __asm__("d_09d899dc");
extern const char textPosition[] __asm__("s_09a07fb4");
extern const char textEdge[] __asm__("s_09a08000");
extern const char textOffset[] __asm__("s_09a08014");
extern const char textDistance[] __asm__("s_09a08028");
extern const char textEdgeLength[] __asm__("s_09a08038");
extern const char textAngles[] __asm__("s_09a0805c");
extern const char textDifference[] __asm__("s_09a0808c");
extern const char textFound[] __asm__("s_09a080ac");
extern const char textRatio[] __asm__("s_09a080d0");
extern const char textHeights[] __asm__("s_09a080dc");
extern const char textHeight[] __asm__("s_09a08100");

int CGBrunnelRouteSegment::isOnRoad(float x, float y, float angle, float &height, SGBrunnelNamingHint *)
{
    CHBTrace trace(&traceIsOnRoad);
    trace.info(textPosition, x, y, m_strip.m_left[0].x(), m_strip.m_left[0].y(), m_strip.m_left[0].z(), m_strip.m_left[m_strip.m_left.m_count - 1].x(), m_strip.m_left[m_strip.m_left.m_count - 1].y(),
        m_strip.m_left[m_strip.m_left.m_count - 1].z());
    height = 0;
    for (int i = 0; i < m_strip.m_left.m_count - 1; i++) {
        SGBrunnelVertex edge = m_strip.m_left[i + 1] - m_strip.m_left[i];
        edge.m_z = 0;
        trace.info(textEdge, edge.x(), edge.y(), edge.z());
        if (edge.length() > 0) {
            float distance;
            {
            SGBrunnelVertex offset(x - m_strip.m_left[i].x(), y - m_strip.m_left[i].y(), 0);
            trace.info(textOffset, offset.x(), offset.y(), offset.z());
            distance = edge.cross(offset).length() / edge.length();
            }
            trace.info(textDistance, distance);
            if (distance < 30.0f) {
                float difference = 0;
                if (angle != -1.0f) {
                    float direction = arcCosine(edge.x() / edge.length()) * 180.0f / 3.141529f + 90.0f;
                    trace.info(textEdgeLength, edge.x(), edge.y(), edge.length());
                    trace.info(textAngles, direction, angle);
                    trace.info(textDifference, absolute(direction - angle));
                    difference = absolute(direction - angle);
                }
                if (difference < 45.0f || absolute(difference - 180.0f) < 45.0f || absolute(difference - 90.0f) < 45.0f) {
                    trace.info(textFound);
                    SGBrunnelVertex offset(x - m_strip.m_left[i].x(), y - m_strip.m_left[i].y(), 0);
                    trace.info(textOffset, offset.x(), offset.y(), offset.z());
                    distance = offset.length() / edge.length();
                    trace.info(textRatio, distance);
                    height = m_strip.m_left[i].z() * (1.0f - distance) + m_strip.m_left[i + 1].z() * distance;
                    trace.info(textHeights, i, m_strip.m_left[i].z(), i + 1, m_strip.m_left[i + 1].z());
                    trace.info(textHeight, height);
                    return 1;
                }
            }
        }
    }
    return 0;
}
