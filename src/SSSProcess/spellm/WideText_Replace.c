/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int WideText_Replace(const unsigned int *in, unsigned int *out, unsigned char **rules)
{
    unsigned int *end = out + 200;
    const unsigned char *rule;
    const unsigned char *p;
    int len;
    int n;
    int i;
    int count;
    int j;

    while (*in != 0) {
        if (out > end)
            return 9;
        if (*in <= 255) {
            rule = rules[*in];
            for (;;) {
                p = rule;
                len = *p++;
                n = *p++;
                if (n == 0)
                    break;
                i = 1;
                if (in[1] == *p++) {
                    for (;;) {
                        if (i == n)
                            goto matched;
                        i++;
                        if (in[i] != *p++)
                            break;
                    }
                }
                rule += len;
            }
matched:
            in += n + 1;
            j = 0;
            count = len - n - 2;
            while (j < count) {
                *out++ = *p++;
                j++;
            }
        } else {
            *out++ = *in++;
        }
    }
    *out = 0;
    if (out > end)
        return 9;
    return 0;
}
