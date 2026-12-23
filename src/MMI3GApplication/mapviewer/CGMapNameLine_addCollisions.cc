/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameLine.h"

void CGMapNameLine::addCollisions(CGMapCollision *collision)
{
    SGMapNameLineElement *element;
    if (!m_style || (element = m_elements) == 0)
        return;
    do {
        if (m_style->isDecorated() && m_mode == 1) {
            collision->begin(m_type, this, 1, -1, 0);
            SGMapNamePoint size;
            SGMapNamePoint textAnchor;
            SGMapNamePoint anchor;
            m_style->textExtent(&size, &textAnchor, &anchor);
            int offset = 0;
            if (!size.isEmpty())
                offset = anchor.y() - textAnchor.y();
            offset -= m_36;
            const CGMapNameRect &bounds = element->m_bounds;
            collision->addRect(bounds.m_origin.x(), bounds.m_origin.y() - offset, bounds.m_origin.x() + bounds.m_size.width(), bounds.m_origin.y() + bounds.m_size.height() - offset);
            collision->end();
        } else if (element->m_letters) {
            unsigned char i = 0;
            collision->begin(m_type, this, 1, -1, 0);
            if (m_style->m_fonts->isRotated() && m_mode != 1) {
                for (; i < m_text->m_length; i++) {
                    int left, top, right, bottom;
                    element->m_letters[i].extent(&left, &top, &right, &bottom);
                    collision->addRect(left, top, right, bottom);
                }
            } else {
                for (; i < m_text->m_length; i++) {
                    const SGMapNameLetter &letter = element->m_letters[i];
                    collision->addRect(letter.m_position.x(), letter.m_position.y(), letter.right(), letter.bottom());
                }
            }
            if (m_style->isDecorated() && !m_mode) {
                SGMapNamePoint size;
                SGMapNamePoint textAnchor;
                SGMapNamePoint anchor;
                m_style->textExtent(&size, &textAnchor, &anchor);
                if (!size.isEmpty()) {
                    int left = element->m_center.x() - anchor.x();
                    int top = element->m_center.y() - anchor.y();
                    collision->addRect(left, top, left + size.x(), top + size.y());
                }
            }
            collision->end();
        }
        element = element->m_next;
    } while (element);
}
