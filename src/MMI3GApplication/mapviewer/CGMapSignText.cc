/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGNamingText.h"

const unsigned *splitSignText(const unsigned *text, unsigned short *prefix) __asm__("FUN_0927b482");
void capitalizeSignNumber(CGNamingText *text) __asm__("FUN_0927df80");

enum { SectionSign = 0xa7 };

const unsigned *splitSignText(const unsigned *text, unsigned short *prefix)
{
    const unsigned *result = text;
    *prefix = 0;
    if (text) {
        while ((*text && *text != SectionSign) != 0)
            text++;
        if (*text == SectionSign) {
            *prefix = text[-1];
            result = text + 1;
        }
    }
    return result;
}

void capitalizeSignNumber(CGNamingText *text)
{
    unsigned *data = text->data();
    if (data) {
        for (unsigned count = text->capacity(); count; count--) {
            unsigned *code = data++;
            if (*code >= 'a' && *code <= 'z')
                *code -= 'a' - 'A';
        }
    }
}
