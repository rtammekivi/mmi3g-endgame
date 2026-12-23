/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN17CGMapStyleHandler11adjustColorER13CGMapStyleRgb=0x0926e534 */
#include "CGMapStyleHandler.h"

void CGMapStyleHandler::adjustColor(CGMapStyleRgb &color)
{
    if (m_isGray) {
        unsigned red = (unsigned)(color.m_red * m_brightness + 0.5f);
        unsigned green = (unsigned)(color.m_green * m_brightness + 0.5f);
        unsigned blue = (unsigned)(color.m_blue * m_brightness + 0.5f);
        unsigned limit = 255;
        int isTooBright = red > 255 || blue > 255 || green > 255;
        if (isTooBright) {
            unsigned maximum = red >= green ? red : green;
            if (maximum < blue)
                maximum = blue;
            red = (unsigned)((red * limit + 0.5f) / maximum);
            green = (unsigned)((green * 255 + 0.5f) / maximum);
            blue = (unsigned)((blue * 255 + 0.5f) / maximum);
        }
        color.set(red, green, blue, color.m_alpha);
    }
    if (m_60 == 1) {
        unsigned char gray = (unsigned)(color.m_red * 0.2125 + color.m_green * 0.7154 + color.m_blue * 0.0721);
        color.set(gray, gray, gray, color.m_alpha);
    }
}
