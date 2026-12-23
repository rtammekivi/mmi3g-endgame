/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN9CG3DModelC1EPKvi=0x092abf0c _ZN9CG3DModelD1Ev=0x092a9d44 */
#include "CGMapStyle3DMarker.h"

extern const char s_099fc880[] __asm__("s_099fc880");
extern const char s_099fc890[] __asm__("s_099fc890");
extern const char s_099fc898[] __asm__("s_099fc898");
extern const char s_099fc8b4[] __asm__("s_099fc8b4");
extern const char s_099fc8c8[] __asm__("s_099fc8c8");

void CGMapStyleCarsor3D::update(int isStyleChanged)
{
    if (isStyleChanged) {
        m_light = 0;
        m_context->m_path.set(s_099fc880, 6);
        m_context->m_properties.light(m_context->m_path, &m_light);
        m_models = 0;
        m_context->m_path.set(s_099fc890, 3);
        m_context->m_path.set(s_099fc898, 6);
        m_modelCount = m_context->m_properties.models(m_context->m_path, &m_models);
    }
    if (m_models) {
        const unsigned *previous = m_model;
        unsigned i = 0;
        m_model = 0;
        for (; i < m_modelCount && m_models; i++) {
            if (m_context->m_scale >= m_models[i].m_from && m_context->m_scale <= m_models[i].m_to) {
                m_model = &m_models[i].m_model;
                break;
            }
        }
        if (m_model && previous != m_model) {
            delete m_object;
            m_object = 0;
            int size = 0;
            const void *data = archive()->find(*m_model, &size);
            if (data && size)
                m_object = new CG3DModel(data, size);
        }
    } else {
        m_model = 0;
        delete m_object;
        m_object = 0;
    }
}

void CGMapStyleCrosshair3D::update(int isStyleChanged)
{
    if (isStyleChanged) {
        m_light = 0;
        m_context->m_path.set(s_099fc8b4, 6);
        m_context->m_properties.light(m_context->m_path, &m_light);
        m_models = 0;
        m_context->m_path.set(s_099fc8c8, 3);
        m_context->m_path.set(s_099fc8c8, 6);
        m_modelCount = m_context->m_properties.models(m_context->m_path, &m_models);
    }
    if (m_models) {
        const unsigned *previous = m_model;
        unsigned i = 0;
        m_model = 0;
        for (; i < m_modelCount && m_models; i++) {
            if (m_context->m_scale >= m_models[i].m_from && m_context->m_scale <= m_models[i].m_to) {
                m_model = &m_models[i].m_model;
                break;
            }
        }
        if (m_model && previous != m_model) {
            delete m_object;
            m_object = 0;
            int size;
            const void *data = archive()->find(*m_model, &size);
            if (data && size)
                m_object = new CG3DModel(data, size);
        }
    } else {
        m_model = 0;
    }
}
