/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CBrowserGfErrors.h"

extern const char s_setClipping[] __asm__("s_094f4dd4");
extern const char s_setColor[] __asm__("s_094f4dec");
extern const char s_drawRect[] __asm__("s_094f4e04");
extern const char s_drawFlush[] __asm__("s_094f4e18");
extern const char s_drawPolyline[] __asm__("s_094f4e2c");
extern const char s_drawPolyFill[] __asm__("s_094f4e44");
extern const char s_setPenWidth[] __asm__("s_094f4e5c");
extern const char s_error[] __asm__("s_094f4e74");

CHBString CBrowserGfErrors::names(const int calls) const
{
    CHBString text;
    if ((calls & 1) != 0)
        text.append(s_setClipping);
    if ((calls & 2) != 0)
        text.append(s_setColor);
    if ((calls & 4) != 0)
        text.append(s_drawRect);
    if ((calls & 8) != 0)
        text.append(s_drawFlush);
    if ((calls & 16) != 0)
        text.append(s_drawPolyline);
    if ((calls & 32) != 0)
        text.append(s_drawPolyFill);
    if ((calls & 64) != 0)
        text.append(s_setPenWidth);
    return text;
}

void CBrowserGfErrors::add(int calls, int error)
{
    if (error) {
        CHBString text;
        text.format(s_error, names(calls).c_str(), error);
        m_text.append(text);
    }
}
