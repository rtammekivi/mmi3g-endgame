/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties10lineLayersERK14CGMapStylePathPPK19SGMapStyleLineLayerPj=0x08d1c4fc _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 _ZN15CGMapStylePointC2EP17CGMapPointContext=0x0927cc94 _ZN17CGMapStyleTextureC1Ei=0x092afae4 _ZTV14CGMapStyleCity=0x099fcaec _ZN14CGMapStyleCityC1EP17CGMapPointContextti=0x092774a4 _ZN14CGMapStyleCity14releaseTextureEP17SGMapPointDrawing=0x0927756c _ZN14CGMapStyleCity14acquireTextureEP17SGMapPointDrawingi=0x09277608 */
#include "CGMapStyleCity.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCityUpdate __asm__("d_09d8579c");
extern const char s_099fcb48[] __asm__("s_099fcb48");
extern const char s_099fcb50[] __asm__("s_099fcb50");
extern const char s_099fcb60[] __asm__("s_099fcb60");
extern const char s_099fcb68[] __asm__("s_099fcb68");
extern const char s_099fcb70[] __asm__("s_099fcb70");
extern const char s_099fcb78[] __asm__("s_099fcb78");
extern "C" int sprintf(char *text, const char *format, ...);
unsigned findCities(const CGMapStyleProperties *properties, const CGMapStylePath &path,
                    const SGMapStyleCityEntry **entries) __asm__("FUN_08d1ccb4");

CGMapStyleCity::CGMapStyleCity(CGMapPointContext *context, unsigned short type, int isCapital)
    : CGMapStylePoint(context), m_entryCount(0), m_entries(0), m_entry(0), m_texture(0), m_textureUsers(0), m_selectedCount(0),
      m_selectedEntries(0), m_selectedEntry(0), m_textPositions(0), m_textPositionCount(0), m_type(type),
      m_isCapital(isCapital)
{
}

void CGMapStyleCity::releaseTexture(SGMapPointDrawing *drawing)
{
    if (m_textureUsers) {
        m_textureUsers--;
        if (m_textureUsers == 0 && drawing->m_textures) {
            drawing->m_textures->release(m_texture);
            m_texture.m_texture = 0;
        }
    }
}

int CGMapStyleCity::iconHeight()
{
    int height = 0;
    if (!m_texture.m_texture && m_entry && m_entry->m_icon) {
        CGMapStyleImage image;
        int format = 0;
        if (m_context->archive()->load(m_entry->m_icon, image, format))
            height = image.height();
    }
    return height;
}

CGMapStyleTexture *CGMapStyleCity::acquireTexture(SGMapPointDrawing *drawing, int)
{
    if (!m_texture.m_texture && m_entry && m_entry->m_icon) {
        CGMapStyleImage image;
        SGMapStylePosition position;
        int format = 0;
        if (m_context->archive()->load(m_entry->m_icon, image, format)) {
            CGMapTextureManager *textures = drawing->m_textures;
            if (textures && textures->allocate(image.size(), m_texture) && m_texture.m_texture) {
                CGMapStyleImageInitializer *initializer =
                    new CGMapStyleImageInitializer(m_context, m_texture, image.size());
                if (initializer) {
                    position.m_x = position.m_y = 0;
                    initializer->addImage(m_entry->m_icon, position);
                }
                textures->initialize(initializer);
            }
        }
    }
    m_textureUsers += m_texture.m_texture != 0;
    return m_texture.m_texture ? &m_texture : 0;
}

int CGMapStyleCity::iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isSelected)
{
    int isFound = 0;
    const SGMapStyleCityEntry *entry = isSelected && m_selectedEntry ? m_selectedEntry : m_entry;
    if (entry) {
        CGMapNameIcon *icon = m_context->icon(entry->m_icon);
        if (icon) {
            isFound = 1;
            size->m_width = icon->width();
            size->m_height = icon->height();
            anchor->m_x = entry->m_anchor.m_x;
            anchor->m_y = entry->m_anchor.m_y;
        }
    }
    return isFound;
}

void CGMapStyleCity::selectEntry(int isStyleChanged, int isForced, int isSelected, unsigned *count,
                                 const SGMapStyleCityEntry **entries, const SGMapStyleCityEntry **entry)
{
    if (isStyleChanged) {
        char type[12];
        *entries = 0;
        sprintf(type, s_099fcb48, m_type - 67);
        m_context->m_path.set(isSelected ? s_099fcb50 : s_099fcb60, 3);
        m_context->m_path.set(type, 5);
        if (m_isCapital) {
            m_context->m_path.set(s_099fcb68, 6);
            *count = findCities(&m_context->m_properties, m_context->m_path, entries);
        }
        if (!*entries) {
            m_context->m_path.set(s_099fcb70, 6);
            *count = findCities(&m_context->m_properties, m_context->m_path, entries);
        }
    }
    if (*entries) {
        unsigned i = 0;
        const SGMapStyleCityEntry *previous = *entry;
        *entry = 0;
        for (; i < *count; i++) {
            if (m_context->m_scale >= (*entries)[i].m_from && m_context->m_scale <= (*entries)[i].m_to) {
                *entry = &(*entries)[i];
                break;
            }
        }
        if (*entry != previous) {
            int isFound = *entry != 0;
            int isNormal = isSelected == 0;
            if (isFound & isNormal) {
                char name[20];
                m_context->m_path.set(isSelected ? s_099fcb50 : s_099fcb60, 3);
                m_textPositions = 0;
                m_textPositionCount = 0;
                sprintf(name, s_099fcb78, (*entry)->m_textPosition);
                m_context->m_path.set(name, 6);
                m_context->m_properties.lineLayers(m_context->m_path, &m_textPositions, &m_textPositionCount);
            }
        }
    } else {
        *entry = 0;
    }
}

void CGMapStyleCity::update(int isStyleChanged, int isForced)
{
    CHBTrace trace(&traceCityUpdate);
    selectEntry(isStyleChanged, isForced, 0, &m_entryCount, &m_entries, &m_entry);
    selectEntry(isStyleChanged, isForced, 1, &m_selectedCount, &m_selectedEntries, &m_selectedEntry);
}
