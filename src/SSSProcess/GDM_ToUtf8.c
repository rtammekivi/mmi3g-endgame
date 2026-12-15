/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int StarRecUniConv_Init(void **conv, const char *charset, int a, int b, int c);
int StarRecUniConv_XToUTF8(void *conv, const void *in, char **out, unsigned int *len);
int StarRecUniConv_Deinit(void **conv);

extern const char str_ucs2[] __asm__("s_0811c2ac");

int GDM_ToUtf8(char **out, const void *in) __asm__("FUN_08051464");

int GDM_ToUtf8(char **out, const void *in)
{
    int ret = 0;
    void *conv = 0;
    unsigned int len = 0;

    if (out == 0 || *out != 0 || in == 0) {
        ret = 2;
    } else if (StarRecUniConv_Init(&conv, str_ucs2, 0, 0, 0) != 0) {
        ret = 4;
    } else {
        if (StarRecUniConv_XToUTF8(conv, in, out, &len) != 0)
            ret = 3;
        if (StarRecUniConv_Deinit(&conv) != 0)
            ret = 4;
    }
    return ret;
}
