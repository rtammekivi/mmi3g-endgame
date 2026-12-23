/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _Znaj=0x0807e760 _ZdlPv=0x0807e414 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4dataERK14CGMapStylePathPPKjPj=0x08d1db96 _ZN14CGMapStyleAreaC1EP17CGMapStyleContextti=0x0927d400 _ZN21CGMapStyleAreaHandlerD1Ev=0x09271fbc */
#include "CGMapStyleAreaHandler.h"

extern const char s_099fc410[] __asm__("s_099fc410");
extern const char s_099fc418[] __asm__("s_099fc418");
extern const char s_099fc420[] __asm__("s_099fc420");

CGMapStyleAreaHandler::~CGMapStyleAreaHandler()
{
    unsigned i = 0;
    if (m_areas) {
        for (; i < AreaCount; i++)
            m_areas[i].~CGMapStyleArea();
    }
    operator delete(m_areas);
    if (m_heightAreas) {
        for (i = 0; i < m_heightCount; i++)
            m_heightAreas[i].~CGMapStyleArea();
        operator delete(m_heightAreas);
    }
}

void CGMapStyleAreaHandler::loadAreas()
{
    unsigned i = 0;
    m_context->m_path.set(s_099fc410, 3);
    m_context->m_path.set(s_099fc418, 6);
    m_context->m_properties.data(m_context->m_path, &m_heights, &m_heightCount);
    m_areas = (CGMapStyleArea *)operator new(AreaCount * sizeof(CGMapStyleArea));
    if (m_areas) {
        m_areaCount = AreaCount;
        for (; i < (unsigned)m_areaCount; i++)
            new (&m_areas[i]) CGMapStyleArea(m_context, i + FirstType, 0);
    }
    if (m_heightCount) {
        m_heightAreas = (CGMapStyleArea *)operator new(m_heightCount * sizeof(CGMapStyleArea));
        if (m_heightAreas) {
            for (i = 0; i < m_heightCount; i++)
                new (&m_heightAreas[i]) CGMapStyleArea(m_context, i, 1);
        }
    }
    m_context->m_path.set(s_099fc420, 6);
    if (m_context->m_properties.data(m_context->m_path, &m_icons, &m_textureCount) && m_textureCount) {
        m_textures = new unsigned[m_textureCount];
        if (m_textures) {
            for (i = 0; i < m_textureCount; i++)
                m_textures[i] = 0;
        }
    }
}

void CGMapStyleAreaHandler::update(int isStyleChanged, int scale, int isForced, int mode)
{
    unsigned i;
    if (m_areas) {
        i = 0;
        while (i < (unsigned)m_areaCount) {
            m_areas[i].load(isStyleChanged, scale, 0, mode);
            i++;
        }
    }
    if (m_heightAreas) {
        i = 0;
        while (i < m_heightCount) {
            m_heightAreas[i].load(isStyleChanged, scale, 0, mode);
            i++;
        }
    }
}

int CGMapStyleAreaHandler::setNaming(int type, int isEnabled)
{
    int isChanged = 0;
    if (type >= 0 && type < m_areaCount && m_areas)
        isChanged = m_areas[type].setNaming(isEnabled);
    if (type == HeightType && m_heightAreas) {
        for (unsigned i = 0; i < m_heightCount; i++)
            isChanged = m_heightAreas[i].setNaming(isEnabled);
    }
    return isChanged;
}

void CGMapStyleAreaHandler::setPass(int pass)
{
    unsigned i = 0;
    if (m_heightAreas && pass != m_pass
        && (m_heightAreas[0].hasTwoPasses() == 1 || m_heightAreas[1].hasTwoPasses() == 1)) {
        if (m_pass == 0) {
            m_pass = 1;
            for (; i < m_heightCount; i += 2)
                m_heightAreas[i].setPass(0);
            m_heightAreas[m_heightCount - 1].setPass(1);
        } else {
            m_pass = 0;
            for (; i < m_heightCount; i++)
                m_heightAreas[i].setPass(1);
        }
    }
}
