/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameLine.h"

int CGMapNameLine::checkCollisions(CGMapCollision *collision)
{
    int result = 0;
    SGMapNameLineElement *element;
    if (m_style && (element = m_elements) != 0) {
        do {
            if (element->m_letters) {
                unsigned char i = 0;
                if (m_style && m_style->m_fonts->isRotated() && m_mode != 1) {
                    for (; result != CGMapCollision::ResultOccupied && i < m_text->m_length; i++) {
                        int left, top, right, bottom;
                        element->m_letters[i].extent(&left, &top, &right, &bottom);
                        int state = collision->check(left, top, right, bottom, m_type, -1, -1, 0, 0, 0);
                        if ((state & 3) != 0)
                            result = state;
                    }
                } else {
                    for (; result != CGMapCollision::ResultOccupied && i < m_text->m_length; i++) {
                        const SGMapNameLetter &letter = element->m_letters[i];
                        int state = collision->check(letter.m_position.x(), letter.m_position.y(), letter.right(), letter.bottom(), m_type, -1, -1, 0, 0, 0);
                        if ((state & 3) != 0)
                            result = state;
                    }
                }
            }
            element = element->m_next;
        } while (element);
    }
    return result;
}
