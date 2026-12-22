/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strlen=0x0804cc08 strcmp=0x0804bcd4 strncmp=0x0804b44c */
#include "CRGManeuver.h"

extern "C" unsigned int strlen(const char *s);
extern "C" int strcmp(const char *a, const char *b);
extern "C" int strncmp(const char *a, const char *b, unsigned int n);

extern const short *characterTypes __asm__("d_09a610f0");

static inline const char *nameOf(const CRGJunctionName *junction)
{
    return junction->m_data + 7;
}

int CRGJunctionName::isEqual(CRGJunctionName *other)
{
    int result = 1;
    unsigned int length = strlen(nameOf(this));
    if (length) {
        if (length == strlen(nameOf(other))) {
            result = strcmp(nameOf(this), nameOf(other)) == 0;
            if (!result) {
                if (length > 4) {
                    if (characterTypes[m_data[length - 1 + 7]] & 0x212)
                        result = strncmp(nameOf(this), nameOf(other), length - 1) == 0;
                }
            }
        }
    }
    return result;
}
