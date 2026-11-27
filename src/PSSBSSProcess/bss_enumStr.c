/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

extern const struct enumtab mediaResultTab[] __asm__("d_08388778");
extern const struct enumtab bssA2dpResultTab[] __asm__("d_08388760");
extern const struct enumtab bssA2dpReasonTab[] __asm__("d_08388700");
extern const struct enumtab bssAvrcpResultTab[] __asm__("d_083886e8");
extern const struct enumtab bssAvrcpReasonTab[] __asm__("d_08388698");
extern const struct enumtab mediaTypeTab[] __asm__("d_08388680");
extern const struct enumtab a2dpRoleTab[] __asm__("d_08388668");
extern const struct enumtab avrcpRoleTab[] __asm__("d_08388650");
extern const struct enumtab mediaDisposTab[] __asm__("d_08388638");
extern const struct enumtab bssProfileTab[] __asm__("d_08388610");
extern const struct enumtab bssGapErrorTab[] __asm__("d_083885f0");
extern const struct enumtab bssDiscReasonTab[] __asm__("d_083885c8");
extern const struct enumtab bssAvrcpKeyTab[] __asm__("d_08388578");
extern const struct enumtab bssKeyStateTab[] __asm__("d_08388558");
extern const struct enumtab mediaCodingTab[] __asm__("d_08388540");

int MediaResult_fromStr(const char *s, int *out) __asm__("FUN_081fb834");
int BssA2dpResult_fromStr(const char *s, int *out) __asm__("FUN_081fb850");
int BssA2dpReason_fromStr(const char *s, int *out) __asm__("FUN_081fb86c");
int BssAvrcpResult_fromStr(const char *s, int *out) __asm__("FUN_081fb8ac");
int BssAvrcpReason_fromStr(const char *s, int *out) __asm__("FUN_081fb8c8");
int MediaType_fromStr(const char *s, int *out) __asm__("FUN_081fb908");
int MediaType_toStr(int v, const char **out) __asm__("FUN_081fb924");
int A2dpRole_toStr(int v, const char **out) __asm__("FUN_081fb940");
int AvrcpRole_toStr(int v, const char **out) __asm__("FUN_081fb95c");
int MediaDispos_fromStr(const char *s, int *out) __asm__("FUN_081fb978");
int BssProfile_fromStr(const char *s, int *out) __asm__("FUN_081fb994");
int BssProfile_toStr(int v, const char **out) __asm__("FUN_081fb9b0");
int BssGapError_fromStr(const char *s, int *out) __asm__("FUN_081fb9cc");
int BssGapError_toStr(int v, const char **out) __asm__("FUN_081fb9e8");
int BssDisconnectReason_toStr(int v, const char **out) __asm__("FUN_081fba04");
int MCtrl_GetBssAvrcpKeyID(const char *s, int *out) __asm__("FUN_081fba20");
int MCtrl_GetBssAvrcpActionID(const char *s, int *out) __asm__("FUN_081fba3c");
int MediaCoding_fromStr(const char *s, int *out) __asm__("FUN_081fba58");
int MediaCoding_toStr(int v, const char **out) __asm__("FUN_081fba74");

int MediaResult_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, mediaResultTab);
}

int BssA2dpResult_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssA2dpResultTab);
}

int BssA2dpReason_fromStr(const char *s, int *out)
{
    int ret = 0;

    if (s == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (enumtab_fromStr(s, out, bssA2dpReasonTab) != 0)
        *out = 0;
    return ret;
}

int BssAvrcpResult_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssAvrcpResultTab);
}

int BssAvrcpReason_fromStr(const char *s, int *out)
{
    int ret = 0;

    if (s == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (enumtab_fromStr(s, out, bssAvrcpReasonTab) != 0)
        *out = 0;
    return ret;
}

int MediaType_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, mediaTypeTab);
}

int MediaType_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, mediaTypeTab);
}

int A2dpRole_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, a2dpRoleTab);
}

int AvrcpRole_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, avrcpRoleTab);
}

int MediaDispos_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, mediaDisposTab);
}

int BssProfile_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssProfileTab);
}

int BssProfile_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, bssProfileTab);
}

int BssGapError_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssGapErrorTab);
}

int BssGapError_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, bssGapErrorTab);
}

int BssDisconnectReason_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, bssDiscReasonTab);
}

int MCtrl_GetBssAvrcpKeyID(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssAvrcpKeyTab);
}

int MCtrl_GetBssAvrcpActionID(const char *s, int *out)
{
    return enumtab_fromStr(s, out, bssKeyStateTab);
}

int MediaCoding_fromStr(const char *s, int *out)
{
    return enumtab_fromStr(s, out, mediaCodingTab);
}

int MediaCoding_toStr(int v, const char **out)
{
    return enumtab_toStr(v, out, mediaCodingTab);
}

