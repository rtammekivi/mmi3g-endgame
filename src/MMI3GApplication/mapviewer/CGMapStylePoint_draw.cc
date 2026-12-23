/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGNameColorC1Ej=0x08cf939e */
#include "CGMapStylePoint.h"

extern const char s_099fd570[] __asm__("s_099fd570");

void CGMapStylePoint::drawAnimated(CGMapDrawContext *context, const CGNamePoint &position, CGMapDrawTargetPtr &result,
                                   const SGMapStyleAnimationFrame *frames, unsigned frameCount, unsigned icon,
                                   const SGMapStylePosition &anchor, unsigned overlayIcon,
                                   const SGMapStylePosition &overlayAnchor, const CGNamePoint *containedPosition,
                                   unsigned containedIcon, const SGMapStylePosition *containedAnchor)
{
    if (!frames)
        return;
    if (frameCount == 1) {
        CGMapDrawTarget *target = context->begin(1000);
        if (target) {
            if (!containedPosition) {
                CGMapNameIcon *image = m_context->m_images->icon(frames->m_icon, context);
                if (image)
                    context->drawImage(image, CGNameColor(0), relativeTo(position, frames->m_anchor), 0.0f);
            }
            CGMapNameIcon *image = m_context->m_images->icon(icon, context);
            if (image)
                context->drawImage(image, CGNameColor(0), relativeTo(position, anchor), 0.0f);
            image = m_context->m_images->icon(overlayIcon, context);
            if (image)
                context->drawImage(image, CGNameColor(0), relativeTo(position, overlayAnchor), 0.0f);
            if ((containedPosition && containedAnchor) != 0) {
                CGMapNameIcon *contained = m_context->m_images->icon(frames->m_icon, context);
                if (contained)
                    context->drawImage(contained, CGNameColor(0), relativeTo(*containedPosition, frames->m_anchor),
                                       0.0f);
                contained = m_context->m_images->icon(containedIcon, context);
                if (contained)
                    context->drawImage(contained, CGNameColor(0), relativeTo(*containedPosition, *containedAnchor),
                                       0.0f);
            }
            context->end();
            result.attachImage(target, s_099fd570);
        }
    } else {
        CGNamePoint origin(position.m_x, position.m_y);
        int x = 0;
        int y = 0;
        if ((containedPosition && containedAnchor) != 0) {
            x = origin.m_x - containedPosition->m_x;
            y = origin.m_y - containedPosition->m_y;
            origin.set(containedPosition->m_x, containedPosition->m_y);
        }
        CGMapDrawTarget *target = context->beginAnimation(origin.m_x, origin.m_y);
        if (target) {
            for (unsigned i = 0; i < frameCount; i++) {
                const SGMapStyleAnimationFrame &frame = frames[i];
                CGMapNameIcon *image = m_context->m_images->icon(frame.m_icon, context);
                if (image) {
                    int left = frame.m_anchor.m_x;
                    int top = frame.m_anchor.m_y;
                    context->addAnimationImage(image, CGNameColor(0), -left, -top, 0, 0, image->width(),
                                               image->height(), 0);
                }
            }
            CGMapNameIcon *image = m_context->m_images->icon(icon, context);
            if (image) {
                x -= anchor.m_x;
                y -= anchor.m_y;
                context->addAnimationImage(image, CGNameColor(0), x, y, 0, 0, image->width(),
                                           image->height(), 1);
            }
            if ((containedPosition && containedAnchor) != 0) {
                CGMapNameIcon *contained = m_context->m_images->icon(containedIcon, context);
                if (contained) {
                    int left = containedAnchor->m_x;
                    int top = containedAnchor->m_y;
                    context->addAnimationImage(contained, CGNameColor(0), -left, -top, 0, 0, contained->width(),
                                               contained->height(), 1);
                }
            }
            context->endAnimation();
            result.attachAnimation(target, s_099fd570);
        }
    }
}
