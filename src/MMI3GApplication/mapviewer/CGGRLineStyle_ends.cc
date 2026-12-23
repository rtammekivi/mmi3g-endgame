/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-regmove -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGRLineStyle.h"

enum { GL_TEXTURE_2D = 0xde1, GL_BLEND = 0xbe2, GL_TEXTURE_COORD_ARRAY = 0x8078 };

void glDisable(unsigned capability) __asm__("FUN_08049ff4");

static inline int isSet(int id)
{
    return id != -1;
}

void CGGRLineStyle::applyEnd(const SGMapLineEnd *end, const SGMapLineStyle &style, SGGRDrawContext *context) const
{
    if (end) {
        context->graphics()->setRepeated(1);
        context->m_isBlended = end->m_width;
    } else {
        context->m_isBlended = isSet(((const signed char *)&style)[15]);
    }
}

void CGGRLineStyle::end(int isTextured, SGGRDrawContext *context) const
{
    if (isTextured) {
        glDisable(GL_TEXTURE_2D);
        context->graphics()->disableClient(GL_TEXTURE_COORD_ARRAY);
    }
    if (isBlended(context))
        context->graphics()->setAlpha(1.0f);
    if (context->m_isBlended)
        context->graphics()->disable(GL_BLEND);
}
