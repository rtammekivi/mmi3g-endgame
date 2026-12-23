/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sprintf=0x0804bf58 _ZN14CGMapStylePath3setEPKcj=0x08d1c220 _ZN11CGNameColorC1Ej=0x08cf939e _ZN11CGNameColorC1Effff=0x08cf9324 */
#include "CGMapStyleTopTarget.h"

extern const char s_099fca0c[] __asm__("s_099fca0c");
extern const char s_099fca14[] __asm__("s_099fca14");

extern "C" int sprintf(char *target, const char *format, ...);

void CGMapStyleTopTarget::draw(CGMapDrawContext *context, CGMapDrawTargetPtr &result, const CGNamePoint &position,
                               int a, int b, int isSelected)
{
    selectEntry();
    if (m_entry) {
        const SGMapStyleAnimationFrame *frames = 0;
        unsigned frameCount = 0;
        if (isSelected && m_entry->m_animation) {
            char name[28];
            sprintf(name, s_099fca0c, m_entry->m_animation);
            m_context->m_path.set(name, 6);
            frameCount = m_context->m_properties.animation(m_context->m_path, &frames);
        }
        if (frames) {
            SGMapStylePosition none(0, 0);
            drawAnimated(context, position, result, frames, frameCount, m_entry->m_icon, m_entry->m_anchor, 0, none, 0,
                         0, 0);
        } else {
            CGMapNameIcon *icon = m_context->m_images->icon(m_entry->m_icon, context);
            if (icon) {
                CGMapDrawTarget *target = context->begin(m_context->m_layerTable.m_layers[SGMapLayerTable::LayerTopTarget]);
                if (target) {
                    if (isSelected) {
                        CGMapNameIcon *selected = m_context->m_images->icon(m_entry->m_selectedIcon, context);
                        if (selected)
                            context->drawImage(selected, CGNameColor(0),
                                               CGMapSelectedIconPosition(position, m_entry->m_selectedAnchor), 0.0f);
                    }
                    context->drawImage(icon, CGNameColor(0), relativeTo(position, m_entry->m_anchor), 0.0f);
                    context->end();
                    result.attachImage(target, s_099fca14);
                }
            }
        }
    }
}
