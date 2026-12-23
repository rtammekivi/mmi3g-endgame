/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c sprintf=0x0804bf58 memset=0x0804b7cc _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZNK20CGMapStyleProperties4poisERK14CGMapStylePathPPK13SGMapStylePoi=0x08d1cd00 _ZN15CGMapStyleImageD1Ev=0x08c74f10 _ZN26CGMapStyleImageInitializerC1EP17CGMapPointContextR17CGMapStyleTextureRK14SGMapStyleSize=0x09270a44 */
#include "CGMapStyleTopTarget.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceTargetTexture __asm__("d_09d85790");
extern const char s_099fc9b8[] __asm__("s_099fc9b8");
extern const char s_099fc9cc[] __asm__("s_099fc9cc");
extern const char s_099fc9d4[] __asm__("s_099fc9d4");
extern const char s_099fc9e0[] __asm__("s_099fc9e0");
extern const char s_099fc9e8[] __asm__("s_099fc9e8");
extern const char s_099fc9f0[] __asm__("s_099fc9f0");
extern const char s_099fc9f4[] __asm__("s_099fc9f4");
extern const char s_099fc9fc[] __asm__("s_099fc9fc");
extern const char s_099fca08[] __asm__("s_099fca08");
extern "C" int sprintf(char *text, const char *format, ...);
extern "C" void *memset(void *target, int value, unsigned size);

int CGMapStyleTopTarget::iconSize(SGMapStyleIconSize *size, SGMapStylePosition *anchor)
{
    int isFound = 0;
    selectEntry();
    if (m_entry) {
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
    return isFound;
}

void CGMapStyleTopTarget::selectEntry()
{
    if (m_scale == (unsigned)-1 || m_context->m_colorScheme != m_colorScheme || m_context->m_variant != m_variant) {
        m_entries = 0;
        char name[20];
        name[0] = s_099fc9b8[0];
        memset(name + 1, 0, sizeof(name) - 1);
        m_context->m_path.set(s_099fc9cc, 3);
        if (m_kind == KindPreselect)
            sprintf(name, s_099fc9d4);
        if (m_kind == KindFinal)
            sprintf(name, s_099fc9e0);
        if (m_kind == KindIntermediate)
            sprintf(name, s_099fc9e8);
        if (m_kind == KindTop)
            sprintf(name, s_099fc9f0);
        if (m_kind == KindVcard) {
            m_context->m_path.set(s_099fc9f4, 3);
            sprintf(name, s_099fc9f4);
        }
        if (m_kind == KindAlertPoint) {
            m_context->m_path.set(s_099fc9fc, 3);
            sprintf(name, s_099fc9fc);
        }
        m_context->m_path.set(name, 5);
        sprintf(name, s_099fca08, m_id);
        m_context->m_path.set(name, 6);
        m_entryCount = m_context->points(&m_entries);
        m_colorScheme = m_context->m_colorScheme;
        m_variant = m_context->m_variant;
        m_scale = (unsigned)-2;
    }
    if (m_entries) {
        if (m_context->m_scale != m_scale) {
            m_scale = m_context->m_scale;
            if (m_context->m_scale == (unsigned)-1)
                m_scale = 0;
            unsigned i = 0;
            m_entry = 0;
            for (; i < m_entryCount; i++) {
                if (m_scale >= m_entries[i].m_from && m_scale <= m_entries[i].m_to) {
                    m_entry = &m_entries[i];
                    break;
                }
            }
        }
    } else {
        m_entry = 0;
    }
}

CGMapStyleTexture *CGMapStyleTopTarget::acquireTexture(SGMapPointDrawing *drawing)
{
    CHBTrace trace(&traceTargetTexture);
    CGMapStyleTexture *result = 0;
    selectEntry();
    if (m_entry) {
        CGMapStyleImage image;
        SGMapStylePosition position;
        int format = 0;
        if (!m_texture.m_texture && m_context->archive()->load(m_entry->m_icon, image, format)) {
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
    return result;
}

void CGMapStyleTopTarget::releaseTexture(SGMapPointDrawing *drawing)
{
    if (m_textureUsers) {
        m_textureUsers--;
        if (m_textureUsers == 0 && drawing->m_textures) {
            drawing->m_textures->release(m_texture);
            m_texture.m_texture = 0;
        }
    }
}
