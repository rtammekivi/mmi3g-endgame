/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int VCard_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_0804fd20");
int VCard_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_0804fd80");

extern const struct enumtab vcardResultTab[] __asm__("d_082479a8");
extern const struct enumtab bssOppTab[] __asm__("d_08247990");
extern const struct enumtab daResultTab[] __asm__("d_08247948");
extern const struct enumtab vcardRecvStatusTab[] __asm__("d_08247928");
extern const struct enumtab vcardObjectTypeTab[] __asm__("d_08247910");
extern const struct enumtab vcardRecvAcceptTab[] __asm__("d_082478f8");
extern const struct enumtab codecTab[] __asm__("d_082478e0");
extern const struct enumtab vcardRecvMoreTab[] __asm__("d_082478c8");
extern const struct enumtab bssOppPullcompleteStatusTab[] __asm__("d_082478b0");
extern const struct enumtab evStatusTab[] __asm__("d_08247890");
extern const struct enumtab readErrorTab[] __asm__("d_08247870");
extern const struct enumtab bssOppclientTab[] __asm__("d_08247848");
extern const struct enumtab writeErrorTab[] __asm__("d_08247820");

int VcardResult_toStr(int v, const char **out) __asm__("FUN_0804fdb8");
int BssOpp_fromStr(const char *s, int *out) __asm__("FUN_0804fdd4");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_0804fdf0");
int VcardRecvStatus_toStr(int v, const char **out) __asm__("FUN_0804fe0c");
int VcardObjectType_toStr(int v, const char **out) __asm__("FUN_0804fe28");
int VcardRecvAccept_fromStr(const char *s, int *out) __asm__("FUN_0804fe44");
int Codec_fromStr(const char *s, int *out) __asm__("FUN_0804fe60");
int VcardRecvMore_toStr(int v, const char **out) __asm__("FUN_0804fe7c");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_0804fe98");
int BssOppPullcompleteStatus_toStr(int v, const char **out) __asm__("FUN_0804feb4");
int EvStatus_fromStr(const char *s, int *out) __asm__("FUN_0804fed0");
int EvStatus_toStr(int v, const char **out) __asm__("FUN_0804feec");
int ReadError_fromStr(const char *s, int *out) __asm__("FUN_0804ff08");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_0804ff24");
int WriteError_fromStr(const char *s, int *out) __asm__("FUN_0804ff40");

int VcardResult_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, vcardResultTab);
}

int BssOpp_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, bssOppTab);
}

int DaResult_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, daResultTab);
}

int VcardRecvStatus_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, vcardRecvStatusTab);
}

int VcardObjectType_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, vcardObjectTypeTab);
}

int VcardRecvAccept_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, vcardRecvAcceptTab);
}

int Codec_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, codecTab);
}

int VcardRecvMore_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, vcardRecvMoreTab);
}

int BssOppPullcompleteStatus_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, bssOppPullcompleteStatusTab);
}

int BssOppPullcompleteStatus_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, bssOppPullcompleteStatusTab);
}

int EvStatus_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, evStatusTab);
}

int EvStatus_toStr(int v, const char **out)
{
    return VCard_enumToStr(v, out, evStatusTab);
}

int ReadError_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, readErrorTab);
}

int BssOppclient_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, bssOppclientTab);
}

int WriteError_fromStr(const char *s, int *out)
{
    return VCard_enumFromStr(s, out, writeErrorTab);
}
