/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

template <> SGBrunnelCorner &CHBList<SGBrunnelCorner>::operator[](int index) __asm__("FUN_092daa10");

struct SGGRCoord {
    SGGRCoord(float x, float y) : m_x(x), m_y(y) {}
    void set(float x, float y) { m_x = x; m_y = y; }

    float m_x;
    float m_y;
};

void toOutlineCoord(CGBrunnelRouteSegment *segment, const SGGRCoord &position, SGGRCoord &coord) __asm__("FUN_092da090");

extern const int outlineSize __asm__("d_09a0690c");
extern const CHBTraceInfo traceTextureCoords __asm__("d_09d89994");
extern const char textLayer[] __asm__("s_09a08218");
extern const char textCoords[] __asm__("s_09a08228");

void CGBrunnelRouteSegment::setTextureCoords(int layer, int width)
{
    CHBTrace trace(&traceTextureCoords);
    trace.info(textLayer, layer, width);
    int left = (outlineSize - width) / 2 + (width - 1) * outlineSize - 1;
    int right = left + width + 2;
    float x = outlineSize / 2 - 1;
    for (int i = 0; i < m_layers[layer].count(); i += 2) {
        SGGRCoord coord(x, left);
        toOutlineCoord(this, coord, (SGGRCoord &)m_layers[layer][i].m_u);
        coord.set(x, right);
        toOutlineCoord(this, coord, (SGGRCoord &)m_layers[layer][i + 1].m_u);
        trace.info(textCoords, i, m_layers[layer][i].m_u, m_layers[layer][i].m_v, i + 1, m_layers[layer][i + 1].m_u, m_layers[layer][i + 1].m_v);
    }
}
