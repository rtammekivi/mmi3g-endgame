/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DataCtrl_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08060ae0");
int DataCtrl_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_08060b40");

extern const struct enumtab dataTypeTab[] __asm__("d_08261478");
extern const struct enumtab pbResultTab[] __asm__("d_08261428");
extern const struct enumtab phoneCtrlTab[] __asm__("d_08261408");
extern const struct enumtab vcardResultTab[] __asm__("d_082613c8");
extern const struct enumtab bssDisconnectReasonTab[] __asm__("d_082613a0");
extern const struct enumtab bssGapErrorTab[] __asm__("d_08261380");
extern const struct enumtab ddResultTab[] __asm__("d_08261330");
extern const struct enumtab smsResultTab[] __asm__("d_082612e0");

int DataType_fromStr(const char *s, int *out) __asm__("FUN_08060b7c");
int DataType_toStr(int v, const char **out) __asm__("FUN_08060b98");
int PbResult_fromStr(const char *s, int *out) __asm__("FUN_08060bb4");
int PhoneCtrl_fromStr(const char *s, int *out) __asm__("FUN_08060bd0");
int VcardResult_fromStr(const char *s, int *out) __asm__("FUN_08060bec");
int BssDisconnectReason_toStr(int v, const char **out) __asm__("FUN_08060c08");
int BssGapError_fromStr(const char *s, int *out) __asm__("FUN_08060c24");
int BssGapError_toStr(int v, const char **out) __asm__("FUN_08060c40");
int DdResult_fromStr(const char *s, int *out) __asm__("FUN_08060c5c");
int SmsResult_fromStr(const char *s, int *out) __asm__("FUN_08060c78");

int DataType_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, dataTypeTab);
}

int DataType_toStr(int v, const char **out)
{
    return DataCtrl_enumToStr(v, out, dataTypeTab);
}

int PbResult_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, pbResultTab);
}

int PhoneCtrl_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, phoneCtrlTab);
}

int VcardResult_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, vcardResultTab);
}

int BssDisconnectReason_toStr(int v, const char **out)
{
    return DataCtrl_enumToStr(v, out, bssDisconnectReasonTab);
}

int BssGapError_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, bssGapErrorTab);
}

int BssGapError_toStr(int v, const char **out)
{
    return DataCtrl_enumToStr(v, out, bssGapErrorTab);
}

int DdResult_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, ddResultTab);
}

int SmsResult_fromStr(const char *s, int *out)
{
    return DataCtrl_enumFromStr(s, out, smsResultTab);
}
