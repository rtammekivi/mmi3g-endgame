/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int VCardDyn_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_080a06ec");
int VCardDyn_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080a074c");

extern const struct enumtab vCardClassTab[] __asm__("d_082bc8e4");
extern const struct enumtab photoTypeTab[] __asm__("d_082bc844");
extern const struct enumtab bssOppclientTab[] __asm__("d_082bc824");
extern const struct enumtab telTypeTab[] __asm__("d_082bc7a4");

int VCardClass_fromStr(const char *s, int *out) __asm__("FUN_080a091c");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_080a0938");
int PhotoType_fromStr(const char *s, int *out) __asm__("FUN_080a0954");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_080a0970");
int TelType_fromStr(const char *s, int *out) __asm__("FUN_080a098c");

int VCardClass_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, vCardClassTab);
}

int VCardClass_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, vCardClassTab);
}

int PhotoType_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, photoTypeTab);
}

int BssOppclient_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, bssOppclientTab);
}

int TelType_fromStr(const char *s, int *out)
{
    int ret = VCardDyn_enumFromStr(s, out, telTypeTab);

    if (ret != 0) {
        if (out != 0) {
            *out = 0;
            ret = 0;
        } else
            ret = 1;
    }
    return ret;
}
