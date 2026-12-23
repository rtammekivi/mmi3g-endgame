/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameLine.h"

void CGMapNameLine::updateBounds()
{
    if (m_elements && m_style) {
        SGMapNameLineElement *element = m_elements;
        SGMapNamePoint from;
        SGMapNamePoint to;
        while (element) {
            if (element->m_letters) {
                SGMapNamePoint position(&element->m_letters->m_position);
                unsigned char i = 0;
                if (m_style->m_fonts->isRotated() && m_mode != 1)
                    position += element->m_letters->m_offset;
                if (element == m_elements) {
                    from = position;
                    to.m_x = position.m_x + element->m_letters->m_width - 1;
                    to.m_y = position.m_y + element->m_letters->m_height - 1;
                }
                for (; i < m_text->m_length; i++) {
                    SGMapNameLetter *letter = &element->m_letters[i];
                    position = letter->m_position;
                    if (m_style->m_fonts->isRotated() && m_mode != 1)
                        position += letter->m_offset;
                    SGMapNamePoint end(position.m_x + letter->m_width - 1, position.m_y + letter->m_height - 1);
                    if (end.m_x > to.m_x)
                        to.m_x = end.m_x;
                    if (position.m_x < from.m_x)
                        from.m_x = position.m_x;
                    if (end.m_y > to.m_y)
                        to.m_y = end.m_y;
                    if (position.m_y < from.m_y)
                        from.m_y = position.m_y;
                }
            }
            element = element->m_next;
        }
        m_bounds.setPosition(from);
        m_bounds.setWidth(to.m_x - from.m_x + 1);
        m_bounds.setHeight(to.m_y - from.m_y + 1);
    } else {
        m_bounds.setWidth(0);
        m_bounds.setHeight(0);
    }
}
