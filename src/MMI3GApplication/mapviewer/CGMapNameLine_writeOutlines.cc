/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: fprintf=0x0804a7f0 */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapNameLine.h"

struct FILE;

extern "C" int fprintf(FILE *file, const char *format, ...);

extern const char lineFormat[] __asm__("s_09a0025c");

void CGMapNameLine::writeOutlines(FILE *file, CGMapNameContext *view)
{
    if (!file || !m_style)
        return;
    for (SGMapNameLineElement *element = m_elements; element; element = element->m_next) {
        if (element->m_letters) {
            for (unsigned char i = 0; i < m_text->m_length; i++) {
                const SGMapNameLetter &letter = element->m_letters[i];
                SGMapNamePoint position(&letter.m_position);
                if (m_style->m_fonts->isRotated() && m_mode != 1) {
                    position.m_x += letter.m_offset.m_x;
                    position.m_y += letter.m_offset.m_y;
                }
                SGMapNamePoint topLeft(position.x(), position.y());
                SGMapNamePoint topRight(position.x() + letter.width() - 1, position.y());
                SGMapNamePoint bottomRight(position.x() + letter.width() - 1, position.y() + letter.height() - 1);
                SGMapNamePoint bottomLeft(position.x(), position.y() + letter.height() - 1);
                view->context3(topLeft);
                view->context3(topRight);
                view->context3(bottomRight);
                view->context3(bottomLeft);
                fprintf(file, lineFormat, topLeft.x(), topLeft.y(), topRight.x(), topRight.y());
                fprintf(file, lineFormat, topRight.x(), topRight.y(), bottomRight.x(), bottomRight.y());
                fprintf(file, lineFormat, bottomRight.x(), bottomRight.y(), bottomLeft.x(), bottomLeft.y());
                fprintf(file, lineFormat, bottomLeft.x(), bottomLeft.y(), topLeft.x(), topLeft.y());
            }
        }
    }
}
