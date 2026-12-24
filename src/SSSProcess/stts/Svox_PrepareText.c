/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Svox_PrepareText(struct Svox *svox, int type, const char *text, char **out, unsigned int *size)
    __asm__("FUN_080e1524");

extern char s_081652d4[], s_081652dc[];

int Svox_PrepareText(struct Svox *svox, int type, const char *text, char **out, unsigned int *size)
{
    int ret = 0;
    unsigned int len;
    char *p;
    char *buf;

    if (svox == 0 || out == 0 || size == 0 || svox->item == 0 || svox->itemSize == 0) {
        ret = 1;
    } else {
        switch (type) {
        case 1:
            if (StarRec_PAL_strncpy(svox->item, s_081652d4, 4) == 0) {
                ret = 1;
            } else {
                *out = svox->item;
                *size = svox->itemLen + 4;
            }
            break;
        case 2:
            if (svox->text != 0) {
                internStarRec_PAL_free(svox->text);
                svox->text = 0;
                svox->textSize = 0;
            }
            len = StarRec_PAL_strlen(text);
            if (len == 0 || text == 0) {
                ret = 1;
            } else if (len + 1 > svox->itemSize) {
                len += 5;
                buf = internStarRec_PAL_calloc(len, 1);
                if (buf == 0) {
                    ret = 11;
                } else {
                    svox->text = buf;
                    svox->textSize = len;
                    p = StarRec_PAL_strncpy(svox->text, s_081652dc, 4);
                    if (p != 0)
                        p = StarRec_PAL_strcpy(svox->text + 4, text);
                    if (p == 0) {
                        ret = 1;
                        internStarRec_PAL_free(svox->text);
                        svox->text = p;
                        svox->textSize = (unsigned int)p;
                    } else {
                        *out = svox->text;
                        *size = svox->textSize;
                    }
                }
            } else if (StarRec_PAL_strncpy(svox->item, s_081652dc, 4) == 0 ||
                       StarRec_PAL_strcpy(svox->item + 4, text) == 0) {
                ret = 1;
            } else {
                *out = svox->item;
                *size = svox->itemSize;
            }
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
