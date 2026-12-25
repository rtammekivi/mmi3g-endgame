/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN10CGMapStyleC2EP17CGMapPointContext=0x0926b9c8 _ZTV13CGMapStyleSky=0x099fc760 _ZN10CGMapStyleD2Ev=0x0926b9e4 _ZN13CGMapStyleSkyD1Ev=0x09273478 _ZN13CGMapStyleSkyD0Ev=0x092734a4 _ZdlPv=0x0807e414 _ZN13CGMapStyleSkyC1EP17CGMapPointContext=0x09273430 */
#include "CGMapStyleSky.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceSky __asm__("d_09d856c4");
extern const char s_099fc784[] __asm__("s_099fc784");
extern const char s_099fc790[] __asm__("s_099fc790");

CGMapStyleSky::CGMapStyleSky(CGMapPointContext *context)
    : CGMapStyle(context), m_skyCount(0), m_skies(0), m_sky(0), m_scale(0), m_icon(0), m_40(0), m_layers(0),
      m_layerCount(0), m_isChanged(0)
{
    m_kind = 5;
    m_height = 0.98f;
}

CGMapStyleSky::~CGMapStyleSky()
{
    m_skies = 0;
    m_sky = 0;
    m_icon = 0;
    m_40 = 0;
    m_layers = 0;
}

void CGMapStyleSky::update(int isStyleChanged, bool isForced)
{
    int i = 0;
    CHBTrace trace(&traceSky);
    if (isStyleChanged == 1) {
        m_context->m_path.set(s_099fc784, 6);
        m_skyCount = m_context->m_properties.skies(m_context->m_path, &m_skies);
    }
    if (isStyleChanged == 1 || m_scale != m_context->m_scale) {
        if (m_skies) {
            for (; i < m_skyCount; i++) {
                if (m_context->m_scale >= m_skies[i].m_from && m_context->m_scale <= m_skies[i].m_to) {
                    m_sky = &m_skies[i];
                    break;
                }
            }
            m_scale = m_context->m_scale;
            if (m_skies->m_icon)
                m_icon = m_context->icon(m_skies->m_icon);
            else
                m_icon = 0;
        }
    }
    if (isStyleChanged == 1) {
        m_context->m_path.set(s_099fc790, 6);
        m_layers = 0;
        m_layerCount = m_context->m_properties.skyLayers(m_context->m_path, &m_layers);
    }
    if ((isForced || isStyleChanged) && m_layers) {
        for (unsigned j = 0; j < m_layerCount; j++) {
            if (m_scale >= m_layers[j].m_from && m_scale <= m_layers[j].m_to) {
                m_kind = m_layers[j].m_kind;
                m_height = (float)(double)m_layers[j].m_height * (1.0f / 65536);
                break;
            }
        }
    }
    m_isChanged = 1;
}
