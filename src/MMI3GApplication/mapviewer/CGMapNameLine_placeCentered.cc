/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-builtin -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: sqrtf=0x08049788 __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"

extern "C" float sqrtf(float value);

extern const CHBTraceInfo tracePlaceCentered __asm__("d_09d85c50");
extern const char nameFormat[] __asm__("s_09a00180");
extern const char positionFormat[] __asm__("s_09a0018c");
extern const char rectFormat[] __asm__("s_09a001a0");

const char *lineNameText(const unsigned *name) __asm__("FUN_09294698");

static inline SGMapNameLetter &letterAt(SGMapNameLineElement *element, unsigned short index)
{
    return element->m_letters[index];
}

int CGMapNameLine::placeCentered(CGMapNameContext *view, SGMapNameLineElement *element, int, const SGMapNamePoint &from, const SGMapNamePoint &to)
{
    CHBTrace trace(&tracePlaceCentered);
    if (trace.isEnabled(8))
        trace.info(nameFormat, this, lineNameText(m_text->name()));
    int isPlaced = 0;
    if (element->m_letters) {
        float dx = to.x() - from.x();
        float dy = to.y() - from.y();
        float length = sqrtf(dx * dx + dy * dy);
        if (length != 0) {
            float width = m_textSize.width();
            float step = width / m_text->m_length;
            int height = m_textSize.height();
            dx /= length;
            dy /= length;
            float x = (to.x() + from.x()) * 0.5f;
            float y = (to.y() + from.y()) * 0.5f;
            float half = width * 0.5f;
            x -= dx * half;
            y -= dy * half;
            dx *= step;
            dy *= step;
            unsigned short i;
            for (i = 0; i < m_text->m_length; i++) {
                letterAt(element, i).m_position.m_x = (int)(x - step);
                letterAt(element, i).m_position.m_y = (int)(y - height);
                letterAt(element, i).m_width = (int)(step + step);
                letterAt(element, i).m_height = height * 2;
                if (trace.isEnabled(8)) {
                    trace.info(positionFormat, x, y);
                    trace.info(rectFormat, letterAt(element, i).m_position.x(), letterAt(element, i).m_position.y(),
                               letterAt(element, i).m_position.x() + letterAt(element, i).m_width - 1,
                               letterAt(element, i).m_position.y() + letterAt(element, i).m_height - 1);
                }
                if (view->m_collision->check(letterAt(element, i).m_position.x(), letterAt(element, i).m_position.y(),
                                             letterAt(element, i).m_position.x() + letterAt(element, i).m_width - 1,
                                             letterAt(element, i).m_position.y() + letterAt(element, i).m_height - 1, m_type, -1, -1, 0, 0, 0)
                    == CGMapCollision::ResultOccupied)
                    break;
                reinterpret_cast<unsigned char &>(letterAt(element, i).m_flags) = 0;
                x += dx;
                y += dy;
            }
            isPlaced = i >= m_text->m_length;
        }
    }
    return isPlaced;
}
