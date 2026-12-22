/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Spellm_NormalizeText(struct Spellm *spellm, unsigned int **text, unsigned int **tmp)
{
    unsigned int *out = *text;
    unsigned int *in = out;
    unsigned int *swap;
    int ret = 0;

    while (1) {
        while (*in != '(') {
            if (*in == 0)
                goto done;
            *out++ = *in++;
        }
        while (*in != ')') {
            if (*in == 0)
                return 3;
            in++;
        }
        in++;
    }
done:
    *out = 0;
    if (spellm->replace != 0) {
        ret = WideText_Replace(*text, *tmp, spellm->replace);
        swap = *text;
        *text = *tmp;
        *tmp = swap;
    }
    if (spellm->replace2 != 0 && ret == 0) {
        ret = WideText_Replace(*text, *tmp, spellm->replace2);
        swap = *text;
        *text = *tmp;
        *tmp = swap;
    }
    return ret;
}
