/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 memset=0x0804b7cc memcpy=0x08049910 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4poisERK14CGMapStylePathPPK13SGMapStylePoi=0x08d1cd00 _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 _ZN15CGMapStylePointC2EP17CGMapPointContext=0x0927cc94 _ZN17CGMapStyleTextureC1Ei=0x092afae4 _ZTV13CGMapStylePOI=0x099fcde4 _ZN13CGMapStylePOIC1EP17CGMapPointContexttPPK16SGMapStyleShadowi=0x0927a370 _ZN13CGMapStylePOI14releaseTextureEP17SGMapPointDrawingi=0x0927af64 _ZN13CGMapStylePOI11isContainerEv=0x0927afd0 _ZN13CGMapStylePOI8iconSizeEP18SGMapStyleIconSizeP18SGMapStylePositioni=0x0927a660 _ZN13CGMapStylePOI11acquireIconEP17SGMapPointDrawingi=0x0927ac88 */
#include "CGMapStylePOI.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePoiTexture __asm__("d_09d857c0");
extern const char s_099fce30[] __asm__("s_099fce30");
extern const char s_099fce44[] __asm__("s_099fce44");
extern const char s_099fce58[] __asm__("s_099fce58");
extern const char s_099fce64[] __asm__("s_099fce64");
extern const char s_099fce70[] __asm__("s_099fce70");
extern const char s_099fce78[] __asm__("s_099fce78");
extern const char s_099fce80[] __asm__("s_099fce80");
extern const char s_099fce88[] __asm__("s_099fce88");
extern const char s_099fce94[] __asm__("s_099fce94");
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *target, int value, unsigned size);
extern "C" void *memcpy(void *target, const void *source, unsigned size);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CGMapStylePOI::CGMapStylePOI(CGMapPointContext *context, unsigned short type, const SGMapStyleShadow **shadow,
                             int isGdbType)
    : CGMapStylePoint(context), m_entryCount(0), m_entries(0), m_entry(0), m_type(type), m_subType(0),
      m_scale((unsigned)-1), m_colorScheme(3), m_variant(3), m_texture(0), m_containedTexture(0), m_textureUsers(0),
      m_containedTextureUsers(0), m_isGdbType(isGdbType), m_shadow(shadow)
{
}

void CGMapStylePOI::selectEntry()
{
    unsigned i = 0;
    int isLoaded = 0;
    if (m_scale == (unsigned)-1 || m_context->m_colorScheme != m_colorScheme || m_context->m_variant != m_variant) {
        m_entries = 0;
        char name[20];
        char subName[20];
        memcpy(name, s_099fce30, 13);
        memset(name + 13, 0, sizeof(name) - 13);
        memcpy(subName, s_099fce44, 5);
        memset(subName + 5, 0, sizeof(subName) - 5);
        if (m_type != TypeNone) {
            if (m_type == TypeDefault)
                sprintf(name, s_099fce58);
            else if (m_type == TypeTunnel)
                sprintf(name, s_099fce64);
            else
                sprintf(name, s_099fce70, m_type);
            sprintf(subName, s_099fce78, m_subType);
        }
        if (m_isGdbType == 1)
            m_context->m_path.set(s_099fce80, 3);
        else
            m_context->m_path.set(s_099fce88, 3);
        m_context->m_path.set(name, 5);
        m_context->m_path.set(subName, 6);
        m_entryCount = m_context->points(&m_entries);
        m_colorScheme = m_context->m_colorScheme;
        m_variant = m_context->m_variant;
        m_scale = m_context->m_scale;
        isLoaded = 1;
    }
    if (isLoaded || m_scale != m_context->m_scale) {
        m_entry = 0;
        if (m_entries) {
            m_scale = m_context->m_scale;
            if (m_context->m_scale == (unsigned)-1)
                m_scale = 0;
            for (; i < m_entryCount; i++) {
                if (m_scale >= m_entries[i].m_from && m_scale <= m_entries[i].m_to) {
                    m_entry = &m_entries[i];
                    break;
                }
            }
        }
    }
}

int CGMapStylePOI::iconSize(SGMapStyleIconSize *const size, SGMapStylePosition *const anchor, int isContained)
{
    int isFound = 0;
    selectEntry();
    if (m_entry) {
        if (isContained) {
            int left = 0;
            int top = 0;
            int right = 0;
            int bottom = 0;
            if (m_entry->m_smallIcon) {
                CGMapNameIcon *icon = m_context->icon(m_entry->m_smallIcon);
                if (icon) {
                    const SGMapStylePosition &from = m_entry->m_smallAnchor;
                    left = -from.m_x;
                    top = -from.m_y;
                    right = icon->width() + left;
                    bottom = icon->height() + top;
                }
            } else {
                CGMapStylePOI *container = m_context->containerStyle();
                if ((container && container != this) != 0)
                    container->selectEntry();
                if (container && container->m_entry && container->m_entry->m_icon) {
                    CGMapNameIcon *icon = m_context->icon(container->m_entry->m_icon);
                    if (icon) {
                        const SGMapStylePosition &from = container->m_entry->m_anchor;
                        left = -from.m_x;
                        top = -from.m_y;
                        right = icon->width() + left;
                        bottom = icon->height() + top;
                    }
                }
            }
            if ((m_entry->m_flags & FlagWithIcon) && m_entry->m_icon) {
                CGMapNameIcon *icon = m_context->icon(m_entry->m_icon);
                if (icon) {
                    const SGMapStylePosition &from = m_entry->m_anchor;
                    int iconLeft = -from.m_x;
                    int iconTop = -from.m_y;
                    int iconRight = icon->width() + iconLeft;
                    int iconBottom = icon->height() + iconTop;
                    if (iconLeft < left)
                        left = iconLeft;
                    if (iconTop < top)
                        top = iconTop;
                    if (iconRight > right)
                        right = iconRight;
                    if (iconBottom > bottom)
                        bottom = iconBottom;
                }
            }
            isFound = 1;
            size->m_width = right - left;
            size->m_height = bottom - top;
            anchor->m_x = -left;
            anchor->m_y = -top;
        } else {
            CGMapNameIcon *icon = m_context->icon(m_entry->m_icon);
            if (icon) {
                isFound = 1;
                size->m_width = icon->width();
                size->m_height = icon->height();
                const SGMapStylePosition &from = m_entry->m_anchor;
                anchor->m_x = from.m_x;
                anchor->m_y = from.m_y;
            }
        }
    }
    return isFound;
}

CGMapStyleTexture *CGMapStylePOI::acquireIcon(SGMapPointDrawing *drawing, int isContained)
{
    CHBTrace trace(&tracePoiTexture);
    CGMapStyleTexture *result = 0;
    selectEntry();
    if (m_entry) {
        CGMapStyleImage image;
        int format = 0;
        if (isContained) {
            SGMapStyleIconSize size(0, 0);
            SGMapStylePosition anchor(0, 0);
            SGMapStylePosition position;
            if (!m_containedTexture.m_texture && iconSize(&size, &anchor, 1) && size.m_width
                && size.m_height) {
                CGMapTextureManager *textures = drawing->m_textures;
                if (textures && textures->allocate(size, m_containedTexture) && m_containedTexture.m_texture) {
                    CGMapStyleImageInitializer *initializer =
                        new CGMapStyleImageInitializer(m_context, m_containedTexture, size);
                    if (initializer) {
                        if (m_entry->m_smallIcon
                            && m_context->archive()->load(m_entry->m_smallIcon, image, format) == 1) {
                            position.set(anchor, m_entry->m_smallAnchor);
                            initializer->addImage(m_entry->m_smallIcon, position);
                        } else {
                            CGMapStylePOI *container = m_context->containerStyle();
                            if (container) {
                                if (container != this)
                                    container->selectEntry();
                                format = 0;
                                if (container->m_entry && container->m_entry->m_icon
                                    && m_context->archive()->load(container->m_entry->m_icon, image, format) == 1) {
                                    const SGMapStylePosition &from = container->m_entry->m_anchor;
                                    int left = anchor.m_x - from.m_x;
                                    int top = anchor.m_y - from.m_y;
                                    if ((left < 0 || top < 0) != 0)
                                        hbAssertFailed(625, s_099fce94);
                                    position.set(anchor, container->m_entry->m_anchor);
                                    initializer->addImage(container->m_entry->m_icon, position);
                                }
                            }
                        }
                        format = 0;
                        if ((m_entry->m_flags & FlagWithIcon) && m_entry->m_icon
                            && m_context->archive()->load(m_entry->m_icon, image, format) == 1) {
                            position.set(anchor, m_entry->m_anchor);
                            initializer->addImage(m_entry->m_icon, position);
                        }
                        textures->initialize(initializer);
                    }
                }
            }
            m_containedTextureUsers += m_containedTexture.m_texture != 0;
            result = m_containedTexture.m_texture ? &m_containedTexture : 0;
        } else {
            SGMapStylePosition position;
            if (!m_texture.m_texture && m_context->archive()->load(m_entry->m_icon, image, format) == 1) {
                const SGMapStyleSize &size = image.size();
                if (size.m_width && size.m_height) {
                    CGMapTextureManager *textures = drawing->m_textures;
                    if (textures && textures->allocate(size, m_texture) && m_texture.m_texture) {
                        CGMapStyleImageInitializer *initializer =
                            new CGMapStyleImageInitializer(m_context, m_texture, image.size());
                        if (initializer) {
                            position.m_x = 0;
                            position.m_y = 0;
                            initializer->addImage(m_entry->m_icon, position);
                            textures->initialize(initializer);
                        }
                    }
                }
            }
            m_textureUsers += m_texture.m_texture != 0;
            result = m_texture.m_texture ? &m_texture : 0;
        }
    }
    return result;
}

void CGMapStylePOI::releaseTexture(SGMapPointDrawing *drawing, int isContained)
{
    if (isContained) {
        if (m_containedTextureUsers) {
            m_containedTextureUsers--;
            if (m_containedTextureUsers == 0 && drawing->m_textures) {
                drawing->m_textures->release(m_containedTexture);
                m_containedTexture.m_texture = 0;
            }
        }
    } else {
        if (m_textureUsers) {
            m_textureUsers--;
            if (m_textureUsers == 0 && drawing->m_textures) {
                drawing->m_textures->release(m_texture);
                m_texture.m_texture = 0;
            }
        }
    }
}

int CGMapStylePOI::isContainer()
{
    selectEntry();
    int result = 0;
    if (m_entry && (m_entry->m_flags >> ContainerBit & 1))
        result = 1;
    return result;
}
