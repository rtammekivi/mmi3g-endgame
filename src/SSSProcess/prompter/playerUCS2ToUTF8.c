/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_Deinit(void **conv);
int StarRecUniConv_XToUTF8(void *conv, const void *in, char **out, unsigned int *len);

int playerUCS2ToUTF8(const unsigned short *in, char **out) __asm__("FUN_08061a94");

extern char s_08131c5c[];

int playerUCS2ToUTF8(const unsigned short *in, char **out)
{
    int ret;
    void *conv;
    unsigned int len;

    if (in == 0) {
        ret = 0;
    } else if (out == 0) {
        ret = 0;
    } else if (*out != 0) {
        ret = 0;
    } else {
        len = 0;
        conv = 0;
        if (StarRecUniConv_Init(&conv, s_08131c5c, 0, 0, 0) != 0) {
            ret = 0;
        } else if (StarRecUniConv_XToUTF8(conv, in, out, &len) != 0) {
            ret = 0;
        } else {
            ret = 1;
            if (len == 0)
                ret = 0;
        }
        if (conv != 0) {
            if (StarRecUniConv_Deinit(&conv) != 0)
                ret = 0;
        }
    }
    return ret;
}
