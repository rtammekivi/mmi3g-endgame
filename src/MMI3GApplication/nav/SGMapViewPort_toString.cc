/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "MapPresCtrl.h"

struct SGPointDelta {
    CHBString toString() const __asm__("FUN_0856009c");

    int m_x;
    int m_y;
    int m_diffX;
    int m_diffY;
};

extern const char s_point[] __asm__("s_0955ddb0");
extern const char s_x[] __asm__("s_0955ddbc");
extern const char s_y[] __asm__("s_0955ddcc");
extern const char s_diffX[] __asm__("s_0955dddc");
extern const char s_diffY[] __asm__("s_0955ddec");
extern const char s_close[] __asm__("d_0955ddf8");
extern const char s_viewPort[] __asm__("s_0955ddfc");
extern const char s_position[] __asm__("s_0955de08");
extern const char s_separator[] __asm__("d_0955de14");
extern const char s_rotation[] __asm__("s_0955de18");
extern const char s_scale[] __asm__("s_0955de28");

CHBString SGPointDelta::toString() const
{
    CHBString text;
    CHBString part;
    text.append(CHBString(s_point));
    part.format(s_x, m_x);
    text.append(part);
    part.format(s_y, m_y);
    text.append(part);
    part.format(s_diffX, m_diffX);
    text.append(part);
    part.format(s_diffY, m_diffY);
    text.append(part);
    text.append(CHBString(s_close));
    return text;
}

CHBString SGMapViewPort::toString() const
{
    CHBString text;
    CHBString part;
    text.append(CHBString(s_viewPort));
    text.append(CHBString(s_position));
    text.append(m_position.toString());
    text.append(CHBString(s_separator));
    part.format(s_rotation, rotation());
    text.append(part);
    part.format(s_scale, m_scale);
    text.append(part);
    text.append(CHBString(s_close));
    return text;
}
