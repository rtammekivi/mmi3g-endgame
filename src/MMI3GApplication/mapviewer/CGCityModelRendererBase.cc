/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 _ZTV23CGCityModelRendererBase=0x09a177a8 _ZN21CGSceneryImageManagerC1Ei=0x0936824c _ZN15CGCityTileAreasC1Ev=0x09323540 _ZN13CHBSortedListI25CGCityTransparentBuilding22CGCityCompareDistancesEC1Ei=0x0936301c _ZN20CGCityMaterialColorsC1Ev=0x0936b0c0 _ZN20CGCityModelSemaphoreC1Eii=0x08084800 _ZN22CGCityLandUseMaterialsC1Ev=0x09364b04 _ZN7CHBListI17CGCityVisibleSpotEC1Ev=0x0936288c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEC1Ev=0x08d12fc8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1Ev=0x08d12fe0 memset=0x0804b7cc _ZN23CGCityModelRendererBaseC1Eii=0x09364b1c */
extern "C" void *memset(void *to, int value, unsigned size);

#include "CGCityModelRendererBase.h"

template <> CHBList<CGSceneryTilePointer>::CHBList();
template <> CHBList<CGSceneryTilePointer>::~CHBList();
template <> CHBList<CGSceneryImagePointer>::CHBList();
template <> CHBList<CGSceneryImagePointer>::~CHBList();

CGCityModelRendererBase::CGCityModelRendererBase(int textureLimit, int textureMemory)
    : m_transparentBuildings(1), m_textures(textureMemory), m_292(1), m_isTextureActive(0), m_alpha(0), m_356(textureLimit),
      m_fadeStart(0), m_fadeLength(1), m_semaphore(1, 0), m_style(0), m_isTextureSpaceLeft(1)
{
    memset(&m_texture, 0, sizeof(m_texture));
}

int CGCityModelRendererBase::isUpdateNeeded()
{
    if (m_textures.isUpdateNeeded())
        return 1;
    CGCityModelLock lock(&m_semaphore);
    bool isIdle = m_containers.count() == 0;
    return !isIdle;
}

void CGCityModelRendererBase::setScale(const CGSceneryPoint &scale)
{
    if (!m_scale.isSame(scale, 0.0001f)) {
        m_scale = scale;
        for (int i = 0; i < tileCount(); i++)
            editableTile(i).setScale(scale);
    }
}

int CGCityModelRendererBase::detailLevel(unsigned char levels, unsigned char alternateLevels, float distance) const
{
    int level = 0;
    if (m_style) {
        unsigned enabled = m_style->detailLevels().levelsAt(distance);
        unsigned available = levels | alternateLevels;
        if (!available)
            available = 1;
        unsigned mask = available & enabled;
        level = -1;
        while (mask) {
            mask >>= 1;
            level++;
        }
    }
    return level;
}
