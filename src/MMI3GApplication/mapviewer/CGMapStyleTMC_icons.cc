/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties5iconsERK14CGMapStylePathPPK14SGMapStyleIcon=0x08d1cbb8 _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 */
#include "CGMapStyleTMC.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceTmcTexture __asm__("d_09d857b4");
extern const char s_099fcd60[] __asm__("s_099fcd60");
extern const char s_099fcd68[] __asm__("s_099fcd68");
extern const char s_099fcd6c[] __asm__("s_099fcd6c");
extern "C" int sprintf(char *text, const char *format, ...);

void CGMapStyleTMC::selectEntry()
{
    int isLoaded = 0;
    if (m_scale == (unsigned)-1 || m_context->m_colorScheme != m_colorScheme || m_context->m_variant != m_variant) {
        char name[12];
        m_entries = 0;
        sprintf(name, s_099fcd60, m_id);
        m_context->m_path.set(s_099fcd68, 3);
        m_context->m_path.set(name, 6);
        m_entryCount = m_context->m_properties.icons(m_context->m_path, (const SGMapStyleIcon **)&m_entries);
        m_colorScheme = m_context->m_colorScheme;
        m_variant = m_context->m_variant;
        m_scale = m_context->m_scale;
        isLoaded = 1;
    }
    if (isLoaded || m_scale != m_context->m_scale) {
        unsigned i = 0;
        m_entry = 0;
        if (m_entries) {
            for (; i < m_entryCount; i++) {
                const SGMapStyleTmcEntry *entry = &m_entries[i];
                if (m_context->m_scale >= entry->m_from && m_context->m_scale <= entry->m_to) {
                    m_entry = entry;
                    break;
                }
            }
            m_scale = m_context->m_scale;
        }
    }
    m_context->m_path.set(s_099fcd6c, 6);
    int value = 0;
    if (m_context->m_properties.number(m_context->m_path, &value) == 1)
        m_isAlwaysColored = value != 0;
}

int CGMapStyleTMC::iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor, int isOnRoute)
{
    int isFound = 0;
    selectEntry();
    if (m_entry) {
        unsigned key = isOnRoute ? m_entry->m_icon : m_entry->m_grayIcon;
        CGMapNameIcon *icon = m_context->icon(key);
        if (icon) {
            size->m_width = icon->width();
            size->m_height = icon->height();
            const SGMapStylePosition &from = isOnRoute ? m_entry->m_anchor : m_entry->m_grayAnchor;
            isFound = 1;
            anchor->m_x = from.m_x;
            anchor->m_y = from.m_y;
        }
    }
    return isFound;
}

void CGMapStyleTMC::releaseIcon(SGMapPointDrawing *drawing, int isOnRoute)
{
    unsigned short &users = isOnRoute ? m_textureUsers : m_grayTextureUsers;
    CGMapStyleTexture &texture = isOnRoute ? m_texture : m_grayTexture;
    if (users) {
        users--;
        if (users == 0 && drawing->m_textures) {
            drawing->m_textures->release(texture);
            texture.m_texture = 0;
        }
    }
}

CGMapStyleTexture *CGMapStyleTMC::acquireIcon(SGMapPointDrawing *drawing, int isOnRoute)
{
    CHBTrace trace(&traceTmcTexture);
    CGMapStyleTexture *result = 0;
    selectEntry();
    int isColored = m_isAlwaysColored && !m_context->m_isMonochrome ? 1 : isOnRoute;
    if (m_entry) {
        CGMapStyleImage image;
        unsigned icon = isColored ? m_entry->m_icon : m_entry->m_grayIcon;
        CGMapStyleTexture &texture = isColored ? m_texture : m_grayTexture;
        SGMapStylePosition position;
        int format = 0;
        if (!texture.m_texture && m_context->archive()->load(icon, image, format) == 1) {
            const SGMapStyleSize &size = image.size();
            if (size.m_width && size.m_height) {
                CGMapTextureManager *textures = drawing->m_textures;
                if (textures && textures->allocate(size, texture) && texture.m_texture) {
                    CGMapStyleImageInitializer *initializer =
                        new CGMapStyleImageInitializer(m_context, texture, image.size());
                    if (initializer) {
                        position.m_x = 0;
                        position.m_y = 0;
                        initializer->addImage(icon, position);
                        textures->initialize(initializer);
                    }
                }
            }
        }
        if (isColored)
            m_textureUsers += texture.m_texture != 0;
        else
            m_grayTextureUsers += texture.m_texture != 0;
        result = texture.m_texture ? &texture : 0;
    }
    return result;
}
