/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGBrunnelRoadListC1Ev=0x092a61d0 _ZN17CGBrunnelRoadListD1Ev=0x092a62f8 glEnable=0x0804c1f8 glEnableClientState=0x080499d4 glDisableClientState=0x0804c658 glDisable=0x08049ff4 glShadeModel=0x0804c930 */
#include "CHBTrace.h"
#include "CG3DBrunnelMgr.h"

extern const CHBTraceInfo traceBrunnelDrawAll __asm__("d_09d88fec");
extern const char textScale[] __asm__("s_09a01874");

enum {
    GL_LIGHTING = 0xb50,
    GL_BLEND = 0xbe2,
    GL_TEXTURE_2D = 0xde1,
    GL_FLAT = 0x1d00,
    GL_SMOOTH = 0x1d01,
    GL_VERTEX_ARRAY = 0x8074,
    GL_NORMAL_ARRAY = 0x8075,
    GL_COLOR_ARRAY = 0x8076,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern "C" {
void glEnable(int capability);
void glDisable(int capability);
void glEnableClientState(int array);
void glDisableClientState(int array);
void glShadeModel(int mode);
}

void CG3DBrunnelMgr::drawAll(float scale, int layer, int, CGVertexBufferManager *manager, CGBrunnelTextures *textures, int isCarmine)
{
    CHBTrace trace(&traceBrunnelDrawAll);
    trace.info(textScale, m_is3D, layer, m_maximumScale);
    if (m_is3D) {
        glEnableClientState(GL_COLOR_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_LIGHTING);
        glDisableClientState(GL_NORMAL_ARRAY);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glShadeModel(GL_FLAT);
        for (int i = 0; i < m_brunnels.count(); i++)
            m_brunnels[i]->prepare(scale, m_scale, layer, m_previousLayer != layer, isCarmine);
        textures->shadow()->bind();
        CGBrunnelRoadList roads;
        for (int i = 0; i < m_brunnels.count(); i++)
            m_brunnels[i]->draw(manager, roads);
        for (int i = 0; i < roads.count(); i++)
            roads[i]->draw(manager);
        glShadeModel(GL_SMOOTH);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_BLEND);
    }
    m_previousLayer = m_layer;
    m_layer = layer;
}
