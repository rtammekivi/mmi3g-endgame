/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"
#include "wbxml.h"

struct smlc_status {
    char pad00[0x28];
    struct wbxml_in data;
};

int wbxml_StrToUInt(struct wbxml_in *s) __asm__("FUN_080da1ac");
int smlc_StatusChal(struct smlc_status *s) __asm__("FUN_080c60d4");

int smlc_HdrStatus(struct smlc_status *s) __asm__("FUN_080d9c1c");

int smlc_HdrStatus(struct smlc_status *s)
{
    unsigned short code = wbxml_StrToUInt(&s->data);
    unsigned short st;

    smlc.openMode = 0;
    if (smlc.cb->mode <= 3 && ((unsigned short)(code - 200) <= 10 || code == 225))
        return smlc_StatusChal(s);
    switch (code) {
    case 222:
    case 223:
    case 1200:
    case 1222:
    case 1225:
        st = 200;
        break;
    case 221:
    case 1201:
    case 1224:
        st = 400;
        break;
    default:
        st = 501;
        break;
    }
    smlc.pending = st;
    return 0;
}
