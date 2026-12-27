/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGMapNameIconC2Ev=0x0929d79c _ZN13CGMapNameIconD2Ev=0x0929d8d4 _ZN21CGMapNameIconWithTextC1EP15SGMapNameSource=0x0929a3f8 _ZN21CGMapNameIconWithTextD1Ev=0x0929a4c4 _ZN21CGMapNameIconWithTextD0Ev=0x0929a548 _ZTV21CGMapNameIconWithText=0x09a00818 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN17CGMapStyleTextureC1Ei=0x092afae4 __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a008a8"
#include "CGMapNameIconWithText.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceIconWithText __asm__("d_09d85d6c");
extern const CHBTraceInfo traceShowText __asm__("d_09d85d78");
extern const char textName[] __asm__("s_09a008d8");
extern const char textNameId[] __asm__("s_09a008c4");
extern const char textPositions[] __asm__("s_09a008dc");

extern char iconTextBuffer[] __asm__("d_09d85d9c");

const char *iconTextName(const unsigned *name) __asm__("FUN_0929a3c0");

const char *iconTextName(const unsigned *name)
{
    iconTextBuffer[0] = 0;
    if (name) {
        char *to = iconTextBuffer;
        while (*name)
            *to++ = *name++;
        *to = 0;
    }
    return iconTextBuffer;
}

CGMapNameIconWithText::CGMapNameIconWithText(SGMapNameSource *source)
    : m_isWithoutFace(0), m_text(source->m_text), m_labelCount(0), m_id(0), m_textPriority(-1), m_textScale(0), m_texture(0),
      m_textLine(0), m_textStyle(0)
{
    if (!source->m_text)
        hbAssertFailed(70, mapNameFile);
    source->m_text = 0;
}

CGMapNameIconWithText::~CGMapNameIconWithText()
{
    if (m_texture.m_texture)
        hbAssertFailed(79, mapNameFile);
    m_text->destroy();
}

void CGMapNameIconWithText::setText(CGMapNameContext *view, const SGMapNameSource &source)
{
    CGMapNameIcon::set(view, source);
    m_id = source.m_id;
    m_isWithoutFace = source.m_isWithoutFace;
    m_textPriority = source.m_textPriority;
    m_target.setOwner(1 ^ m_isWithoutFace, 219);
}

void CGMapNameIconWithText::release(CGMapNameDrawContext *context)
{
    if (m_target.isFace()) {
        if (m_target.image())
            m_target.release(context);
        if (m_texture.m_texture) {
            CGMapNameTextureManager *textures = context->m_textures;
            if (textures) {
                textures->release(&m_texture);
                m_texture.m_texture = 0;
            }
        }
        if (m_style)
            cityStyle()->releaseTextTexture(context);
    }
    CGMapNameIcon::release(context);
}

int CGMapNameIconWithText::releaseImages(CGMapNameContext *, const SGMapNamePoint &, CGMapNameDrawContext *context, void *const target, int mode)
{
    int isKept = 0;
    m_drawMode = mode;
    if (mode == CGMapNameTarget::KindImage) {
        if (m_target.image()) {
            isKept = 1;
            if (context->isImageUnused(m_target.image())) {
                m_target.release(context);
                isKept = 0;
            }
        }
    } else if (mode == CGMapNameTarget::KindFace) {
        if (m_target.image()) {
            const SGMapNameTileSet *tiles = static_cast<const SGMapNameTileSet *>(target);
            if (tiles->indexOf(m_tile) >= tiles->m_count) {
                if (context->m_textures) {
                    context->m_textures->release(&m_texture);
                    m_texture.m_texture = 0;
                }
                m_target.release(context);
                if (m_style)
                    cityStyle()->releaseTextTexture(context);
            } else {
                isKept = 1;
            }
        }
    }
    return isKept;
}

int CGMapNameIconWithText::check(CGMapCollision *collision, int ignored, int isExact)
{
    int result = 0;
    unsigned char i = 0;
    int offset = 0;
    if (m_drawMode == 1 && m_style)
        offset = -(cityStyle()->iconHeight() / 2);
    for (; (i < m_labelCount) & (result != CGMapCollision::ResultOccupied); i++) {
        int left = m_labels[i].m_position.x() + m_labels[i].m_rect.x();
        int top = m_labels[i].m_position.y() + offset + m_labels[i].m_rect.y();
        result = collision->check(left, top, left + m_labels[i].m_rect.width(), top + m_labels[i].m_rect.height(),
                                  (short)m_type, -1, -1, ignored, isExact, m_id);
    }
    return result;
}

void CGMapNameIconWithText::textBounds(SGMapNamePoint *from, SGMapNamePoint *to, SGMapNamePoint *anchor)
{
    SGMapNamePoint size;
    if (m_style && cityStyle()->textBounds(&size, anchor, 0)) {
        *from = m_position - *anchor;
        *to = *from + size;
    }
}

void CGMapNameIconWithText::addCollisions(CGMapCollision *collision)
{
    if (m_style) {
        unsigned char i = 0;
        collision->begin(m_type, this, 0, -1, m_id);
        SGMapNamePoint from(0, 0);
        SGMapNamePoint to(0, 0);
        SGMapNamePoint anchor(0, 0);
        textBounds(&from, &to, &anchor);
        collision->addRect(from.m_x, from.m_y, to.m_x, to.m_y);
        int offset = 0;
        if (m_drawMode == 1 && m_style)
            offset = -(cityStyle()->iconHeight() / 2);
        for (; i < m_labelCount; i++) {
            int left = m_labels[i].m_position.x() + m_labels[i].m_rect.x();
            int top = m_labels[i].m_position.y() + offset + m_labels[i].m_rect.y();
            collision->addRect(left, top, left + m_labels[i].m_rect.width(), top + m_labels[i].m_rect.height());
        }
        collision->end();
    }
}

int CGMapNameIconWithText::collectText(CGMapNameContext *view, const SGMapNamePoint &point, int radius, void *result)
{
    int isFound = 0;
    CGMapNameRect rect;
    CGMapNameIcon::boundingRect(rect, view);
    if (isNearRect(rect.x(), rect.y(), rect.x() + rect.width(),
                   rect.y() + rect.height(), point, radius))
        isFound = 1;
    for (unsigned char i = 0; !isFound && i < labelCount(); i++) {
        if (isNearRect(m_labels[i].m_rect.x() + m_labels[i].m_position.x(), m_labels[i].m_rect.y() + m_labels[i].m_position.y(), m_labels[i].m_rect.right() + m_labels[i].m_position.x(), m_labels[i].m_rect.bottom() + m_labels[i].m_position.y(), point, radius))
            isFound = 1;
    }
    if (isFound)
        addResult(view, result, point);
    return isFound;
}

void CGMapNameIconWithText::trace()
{
    CHBTrace trace(&traceIconWithText);
    if (trace.isEnabled(8)) {
        trace.info(textName, iconTextName(m_text->name()));
        trace.info(textPositions, m_geoPosition.x(), m_geoPosition.y(), m_position.x(), m_position.y());
    }
}

void CGMapNameIconWithText::boundingRect(CGMapNameRect &rect, CGMapNameContext *view)
{
    CGMapNameIcon::boundingRect(rect, view);
    for (unsigned char i = 0; i < labelCount(); i++) {
        int left = m_labels[i].m_position.x() + m_labels[i].m_rect.x();
        int top = m_labels[i].m_position.y() + m_labels[i].m_rect.y();
        int width = m_labels[i].m_rect.width() + 1;
        int height = m_labels[i].m_rect.height() + 1;
        CGMapNameRect label(SGMapNamePoint(left, top), SGMapNameSize(width, height));
        rect.unite(label);
    }
}

void CGMapNameIconWithText::updateTextScale(CGMapNameContext *const view)
{
    CGMapNameRect rect;
    textRect(&rect);
    if (rect.width()) {
        float width = rect.width();
        float scale = view->scale() * width / width;
        SGMapNamePoint corner(rect.x(), rect.y() + rect.height());
        int x = corner.x() - m_position.x();
        int y = corner.y() - m_position.y();
        m_faceScale = scale;
        m_faceAnchor.m_x = x * scale;
        m_faceAnchor.m_y = y * scale;
    }
}

int CGMapNameIconWithText::show(CGMapNameContext *view, int changes, const SGMapNameSource &source, int kinds,
                                CGMapNameDrawContext *const context, int mode, int isForced, int isFixed)
{
    CHBTrace trace(&traceShowText);
    if (trace.isEnabled(8))
        trace.info(textNameId, iconTextName(m_text->name()), m_id);
    int isPlaced = 0;
    m_geoPosition = source.m_position;
    bool isMoved = !(kinds & 4);
    if (isMoved || view->bufferRect().contains(m_geoPosition)) {
        m_position = m_geoPosition;
        view->toDisplay(m_position);
        m_drawMode = mode;
        m_style = source.m_style;
        m_textPriority = source.m_textPriority;
        if (m_style && m_textPriority >= view->m_minimumPriority && m_style->isVisible()) {
            bool isShown = m_textLine && mode == 1;
            if (isShown && (kinds & 6)) {
                if (m_textLine)
                    m_textScale = (m_textLine + 2) * m_faceScale * 0.5f;
                if (!m_style->isInRange(m_zoom))
                    release(context);
            }
            isPlaced = placeText(view, changes, context, m_textStyle, isForced, mode, 0, isFixed);
            if (isPlaced) {
                m_element = source.m_element;
                m_tile = source.m_tile;
            }
        }
        m_zoom = view->m_zoom;
    }
    return isPlaced;
}
