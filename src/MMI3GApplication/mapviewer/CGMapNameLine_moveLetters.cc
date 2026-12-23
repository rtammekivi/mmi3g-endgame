/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN20SGMapNameLineElementC1Ev=0x09295c6c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_09a00120"
#include "CHBTrace.h"
#include "CGMapNameLine.h"

extern const CHBTraceInfo traceMoveLetters __asm__("d_09d85bfc");
extern const char collisionFormat[] __asm__("s_09a00274");

static inline int isEmptySize(const SGMapNameSize &size)
{
    return !size.width() || !size.height();
}

int CGMapNameLine::moveLetters(CGMapNameContext *view, const SGMapNamePoint &position, const SGMapNameSize &size, const SGMapNamePoint &target,
                                   const SGMapNamePoint &origin, SGMapNameLineElement *&element, SGMapNameLetter *&letters)
{
    CHBTrace trace(&traceMoveLetters);
    int isMoved = 0;
    if (letters) {
        int state = 0;
        int dx = 0;
        int dy = 0;
        if (!isEmptySize(size)) {
            CGMapCollision *collision = view->m_collision;
            int left = position.x() - origin.x();
            int top = position.y() - origin.y();
            state = collision->check(left, top, left + size.width(), top + size.height(), m_type, -1, -1, 0, 0, 0);
        }
        trace.info(collisionFormat, state);
        if (state != CGMapCollision::ResultOccupied) {
            dx = target.x() - origin.x();
            dy = target.y() - origin.y();
            state = view->m_collision->check(position.x() - m_textSize.width() / 2 + dx, position.y() - m_textSize.height() + dy,
                                             position.x() + m_textSize.width() / 2 + dx, position.y() + dy, m_type, -1, -1, 0, 0, 0);
            dx += position.x() - m_textSize.width() / 2;
            dy += position.y();
        }
        trace.info(collisionFormat, state);
        if (state != CGMapCollision::ResultOccupied) {
            if (!element)
                element = new SGMapNameLineElement;
            if (element) {
                if (element->m_letters != letters) {
                    element->m_letters = letters;
                    letters = 0;
                }
                for (int i = m_text->m_length - 1; i >= 0; i--) {
                    element->m_letters[i].m_offset.m_x += dx;
                    (&element->m_letters[i].m_offset)->m_y += dy;
                    element->m_letters[i].m_position.m_x += dx;
                    element->m_letters[i].m_position.m_y += dy;
                }
                element->m_center = position;
                element->m_bounds = CGMapNameRect(position - SGMapNamePoint(m_textSize.width() / 2, m_textSize.height()), m_textSize);
                isMoved = 1;
            }
        }
    }
    return isMoved;
}
