/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int StarRec_PAL_strlen(const char *text);

const char **Srec_GetLanguage(struct Srec *srec) __asm__("FUN_080bf79c");

extern char s_081616c0[], s_081616c8[], s_081616d0[], s_081616d8[], s_081616e0[], s_081616e8[], s_081616f0[],
    s_081616f8[], s_08161700[];

const char **Srec_GetLanguage(struct Srec *srec)
{
    const char **name = (const char **)srec->f1180;
    unsigned int language;

    *name = 0;
    if (srec->params != 0) {
        *name = (const char *)srec->params + 104;
        if (StarRec_PAL_strlen(*name) == 0) {
            language = (unsigned char)(srec->charset >> 24);
            switch (language) {
            case 0: *name = s_081616c0; break;
            case 8: *name = s_081616c8; break;
            case 16: *name = s_081616d0; break;
            case 24: *name = s_081616d8; break;
            case 32: *name = s_081616e0; break;
            case 48: *name = s_081616e8; break;
            case 64: *name = s_081616f0; break;
            case 80: *name = s_081616f8; break;
            case 96: *name = s_08161700; break;
            default: *name = 0; break;
            }
        }
    }
    return name;
}
