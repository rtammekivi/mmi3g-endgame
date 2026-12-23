/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN16CGMapNameTextureC1Ei=0x092afae4 _ZN17CGMapNameLineBaseC2Ev=0x09294028 _ZTV19CGMapNameStreetSign=0x099ffdd0 _ZN19CGMapNameStreetSignC1ER21SGMapStreetSignSource=0x09291500 _ZN15SGMapStreetSignC1Ev=0x09291c58 _ZN14CGTexturedFaceD1Ev=0x092ac3f8 _ZdlPv=0x0807e414 _ZN19CGMapNameStreetSign6isSameERK21SGMapStreetSignSource=0x092925ce */
#define MAPNAME_FILE "s_099ffe4c"
#include "CGMapNameStreetSign.h"

CGMapNameStreetSign::CGMapNameStreetSign(SGMapStreetSignSource &source)
    : m_shape(source.m_shape), m_signs(0), m_signCount(0), m_variant(-1), m_mode(ModeNone), m_texture(0),
      m_faceScale(1), m_faceAnchor(1, 1), m_rotation(0), m_style(0)
{
    m_scaleLevel = 0;
    source.m_shape = 0;
}

SGMapStreetSign::SGMapStreetSign()
    : m_next(0), m_tile(0), m_element(0), m_vertex(0), m_layer(0), m_isVisible(0), m_isKept(0), m_image(0)
{
}

void CGMapNameStreetSign::removeSigns(CGMapNameDrawContext *context)
{
    SGMapStreetSign *sign = m_signs;
    while (sign) {
        SGMapStreetSign *next = sign->m_next;
        if (context)
            removeFace(context, sign);
        delete sign;
        sign = next;
    }
    m_signs = 0;
    m_signCount = 0;
}

void CGMapNameStreetSign::updateScale(CGMapNameContext *const view)
{
    unsigned short width = m_size.m_width;
    bool isUsed = m_signs && width;
    if (isUsed) {
        float scale = m_size.m_width * view->scale();
        if (scale < 0)
            scale = -scale;
        m_faceScale = scale / width;
        m_faceAnchor.setNegated(m_anchor);
    }
}

int CGMapNameStreetSign::releaseImages(CGMapNameContext *view, const SGMapNamePoint &offset, CGMapNameDrawContext *context, void *, int mode)
{
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        if (mode == ModeImage) {
            if (sign->m_image && context->isImageUnused(sign->m_image)) {
                context->releaseImage(sign->m_image);
                sign->m_image = 0;
            }
        } else if (mode == ModeFace) {
            if (sign->m_face && sign->m_face->m_face) {
                if (!view->bufferRect().contains(sign->m_geoPosition)) {
                    context->removeFace(sign->m_face->m_face);
                    delete sign->m_face->m_face;
                    delete sign->m_face;
                    sign->m_face = 0;
                }
            }
        }
    }
    removeWithoutImage();
    return m_signs != 0;
}

int CGMapNameStreetSign::releaseUnusedImages(CGMapNameDrawContext *context, int pass)
{
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        if (!pass) {
            if (sign->m_image && context->isImageUnused(sign->m_image)) {
                context->releaseImage(sign->m_image);
                sign->m_image = 0;
            }
        }
    }
    if (!pass)
        removeWithoutImage();
    return m_signs != 0;
}

void CGMapNameStreetSign::removeWithoutImage()
{
    SGMapStreetSign *sign = m_signs;
    if (!sign)
        return;
    SGMapStreetSign *previous = 0;
    while (sign) {
        SGMapStreetSign *next = sign->m_next;
        if (!sign->m_image) {
            if (previous)
                previous->m_next = next;
            if (sign == m_signs)
                m_signs = next;
            delete sign;
            m_signCount--;
        } else {
            previous = sign;
        }
        sign = next;
    }
}

void CGMapNameStreetSign::addCollisions(CGMapCollision *collision)
{
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        int x = sign->m_position.m_x - m_anchor.m_x;
        int y = sign->m_position.m_y - m_anchor.m_y;
        collision->begin(m_type, this, 1, -1, 0);
        collision->addRect(x, y, x + m_size.m_width - 1, y + m_size.m_height - 1);
        collision->end();
    }
}

void CGMapNameStreetSign::move(const SGMapNamePoint &offset)
{
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next)
        sign->m_position += offset;
}

int CGMapNameStreetSign::isSame(const SGMapStreetSignSource &source)
{
    int isSame = 0;
    if (source.m_type == m_type) {
        if (source.m_type == TypeStreetSign && source.m_style == m_style)
            isSame = m_id == source.m_id;
    }
    return isSame;
}

void CGMapNameStreetSign::removeDiscarded(CGMapNameDrawContext *)
{
    SGMapStreetSign *previous = 0;
    SGMapStreetSign *sign = m_signs;
    while (sign) {
        if (!sign->m_tile) {
            if (!previous)
                m_signs = sign->m_next;
            else
                previous->m_next = sign->m_next;
            SGMapStreetSign *next = sign->m_next;
            if (m_mode == ModeFace && sign->m_face)
                hbAssertFailed(1199, mapNameFile);
            delete sign;
            m_signCount--;
            sign = next;
        } else {
            previous = sign;
            sign = sign->m_next;
        }
    }
}

void CGMapNameStreetSign::discard(CGMapNameDrawContext *context, SGMapStreetSign *sign)
{
    sign->m_tile = 0;
    if (m_mode == ModeImage && sign->m_image) {
        context->releaseImage(sign->m_image);
        sign->m_image = 0;
    }
    removeFace(context, sign);
}

int CGMapNameStreetSign::overlaps(CGMapNameContext *, const CGMapNameRect &rect)
{
    int isOverlapping = 0;
    for (SGMapStreetSign *sign = m_signs; sign; sign = sign->m_next) {
        int left = sign->m_position.m_x - m_anchor.m_x;
        int top = sign->m_position.m_y - m_anchor.m_y;
        int right = left + m_size.m_width - 1;
        int bottom = top + m_size.m_height - 1;
        if (rect.intersects(left, top, right, bottom)) {
            isOverlapping = 1;
            break;
        }
    }
    return isOverlapping;
}
