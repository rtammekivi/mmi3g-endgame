/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct DABShortLabel {
    void build(CHBString &result, CHBString &label) __asm__("FUN_09075eb4");

    short m_mask;
};

static inline int isNeither(int c, int a, int b)
{
    return c != a && c != b;
}

void DABShortLabel::build(CHBString &result, CHBString &label)
{
    for (unsigned i = 0; i < label.length() && i < 16; i++) {
        int c = label.at(i);
        if ((unsigned)c > 32 || (isNeither(c, 32, 13) && isNeither(c, 12, 11) && isNeither(c, 10, 9)))
            break;
        m_mask <<= 1;
    }
    label.trim();
    char buffer[104];
    if (m_mask != 0) {
        char *out = buffer;
        unsigned short bit = 0x8000;
        const char *text = label.c_str();
        if (text != 0) {
            for (unsigned i = 0; i < label.length() && i < 16; i++) {
                const char &c = *text;
                if (c == 0)
                    break;
                if (c > 0) {
                    if ((m_mask & bit) > 0)
                        *out++ = c;
                    text++;
                    bit >>= 1;
                } else if (static_cast<unsigned char>(c) > 0xbf) {
                    for (int n = 0; n <= 5; n++) {
                        if ((m_mask & bit) > 0)
                            *out++ = *text;
                        text++;
                        if (n > 0 && (static_cast<unsigned char>(*text) > 0xbf || *text >= 0))
                            break;
                    }
                    bit >>= 1;
                } else {
                    break;
                }
            }
            *out = 0;
            result = buffer;
            result = result.trim();
            return;
        }
    }
    result.truncate(0);
}
