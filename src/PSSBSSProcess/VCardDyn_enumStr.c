/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int VCardDyn_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_080a06ec");
int VCardDyn_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080a074c");

extern const struct enumtab vcardResultTab[] __asm__("d_082bc9ec");
extern const struct enumtab bssOppserverTab[] __asm__("d_082bc9cc");
extern const struct enumtab daResultTab[] __asm__("d_082bc984");
extern const struct enumtab bssOppPullcompleteStatusTab[] __asm__("d_082bc96c");
extern const struct enumtab vcardImportTab[] __asm__("d_082bc94c");
extern const struct enumtab adrTypeTab[] __asm__("d_082bc90c");

int VcardResult_toStr(int v, const char **out) __asm__("FUN_080a0784");
int BssOppserver_fromStr(const char *s, int *out) __asm__("FUN_080a07a0");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_080a07bc");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_080a07d8");
int BssOppPullcompleteStatus_toStr(int v, const char **out) __asm__("FUN_080a07f4");
int VcardImport_toStr(int v, const char **out) __asm__("FUN_080a0810");
int AdrType_fromStr(const char *s, int *out) __asm__("FUN_080a082c");
int AdrType_toStr(int v, const char **out) __asm__("FUN_080a0860");

int VcardResult_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, vcardResultTab);
}

int BssOppserver_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, bssOppserverTab);
}

int DaResult_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, daResultTab);
}

int BssOppPullcompleteStatus_fromStr(const char *s, int *out)
{
    return VCardDyn_enumFromStr(s, out, bssOppPullcompleteStatusTab);
}

int BssOppPullcompleteStatus_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, bssOppPullcompleteStatusTab);
}

int VcardImport_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, vcardImportTab);
}

int AdrType_fromStr(const char *s, int *out)
{
    int ret = VCardDyn_enumFromStr(s, out, adrTypeTab);

    if (ret != 0) {
        if (out != 0) {
            *out = 0;
            ret = 0;
        } else
            ret = 1;
    }
    return ret;
}

int AdrType_toStr(int v, const char **out)
{
    return VCardDyn_enumToStr(v, out, adrTypeTab);
}
