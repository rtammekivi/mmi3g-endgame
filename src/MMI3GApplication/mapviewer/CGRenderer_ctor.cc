/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -fstrict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 _ZTV10CGRenderer=0x09a0d83c _ZN10CGRendererC2EP14CGImageFactoryP8CGAGLQnxPviP12CGSurfaceQnxS4_S4_PK7CHBListIiES4_=0x0931c1c8 _ZN10CGRendererD2Ev=0x0931c0d0 _ZN10CGRendererD1Ev=0x0931c018 _ZN10CGRendererD0Ev=0x0931bf5c _ZN9CGGRLightC1Ev=0x092f00bc _ZN9CGGRLightD1Ev=0x092f010c _ZN17CGRendererPainterC2Ev=0x092a2400 _ZN17CGRendererPainterD2Ev=0x092a1fa0 _ZN7CGColorC1Ev=0x08cf92cc _ZN7CHBListI15SGRendererImageEC1Ev=0x0931bf28 _ZN7CHBListI15SGRendererImageED1Ev=0x0931beb8 _ZN7CHBListI15SGRendererLabelEC1Ev=0x092e4938 _ZN7CHBListI15SGRendererLabelED1Ev=0x092e4958 _ZN17CGRendererTextureC1Ei=0x092afae4 _ZN14CGRendererFaceD1Ev=0x092ac3f8 _ZN7CHBListI18SGGRLineStyleEntryEC1Ev=0x0931c188 _ZN7CHBListI18SGGRFillStyleEntryEC1Ev=0x0931c1a8 _ZN14CGGRStyleStoreD1Ev=0x092f1468 */
#include "CGRenderer.h"

CGRenderer::CGRenderer(CGImageFactory *factory, CGAGLQnx *graphics, void *images, int unknown, CGSurfaceQnx *device,
                       void *painter, void *listener, const CHBList<int> *configurations, void *owner)
    : m_factory(factory), m_graphics(graphics), m_drawnImages(images), m_456(unknown), m_device(device), m_priority(13),
      m_nameView(0), m_476(0), m_textures(0), m_576(0), m_580(0), m_584(0), m_588(0), m_592(0), m_596(-1), m_600(0), m_604(0), m_608(0), m_612(0), m_616(20), m_620(40), m_640(0), m_texture(0),
      m_face(0), m_660(0), m_styles(0), m_painter(painter), m_listener(listener), m_820(0)
{
    m_ambient[0] = 0.2f;
    m_ambient[1] = 0.2f;
    m_ambient[2] = 0.2f;
    m_configurations = configurations;
    m_owner = owner;
    m_brightness = 0.8f;
    m_20 = 0;
}
