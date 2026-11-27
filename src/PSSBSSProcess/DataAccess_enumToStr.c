/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DataAccess_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080625a8");

extern const struct enumtab pbCatTab[] __asm__("d_08265b30");
extern const struct enumtab phoneVendorTab[] __asm__("d_08265a08");
extern const struct enumtab phoneModelTab[] __asm__("d_08265790");
extern const struct enumtab evStatusTab[] __asm__("d_08265770");
extern const struct enumtab vCardClassTab[] __asm__("d_08265748");
extern const struct enumtab codecTab[] __asm__("d_082656e8");
extern const struct enumtab bssOppclientTab[] __asm__("d_08265598");
extern const struct enumtab daObjectTab[] __asm__("d_08265568");
extern const struct enumtab oppObjtypeTab[] __asm__("d_08265548");
extern const struct enumtab bssPbapFormatTab[] __asm__("d_08265518");
extern const struct enumtab vCardTokenTab[] __asm__("d_08265450");
extern const struct enumtab vCardPropertyTab[] __asm__("d_08265300");
extern const struct enumtab vCardParamTab[] __asm__("d_082650b8");

int PbCat_toStr(int v, const char **out) __asm__("FUN_080625e4");
int PhoneVendor_toStr(int v, const char **out) __asm__("FUN_08062600");
int PhoneModel_toStr(int v, const char **out) __asm__("FUN_0806261c");
int EvStatus_toStr(int v, const char **out) __asm__("FUN_08062638");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_08062654");
int Codec_toStr(int v, const char **out) __asm__("FUN_08062670");
int BssOppclient_toStr(int v, const char **out) __asm__("FUN_0806268c");
int DaObject_toStr(int v, const char **out) __asm__("FUN_080626a8");
int OppObjtype_toStr(int v, const char **out) __asm__("FUN_080626c4");
int BssPbapFormat_toStr(int v, const char **out) __asm__("FUN_080626e0");
int VCardToken_toStr(int v, const char **out) __asm__("FUN_080626fc");
int VCardProperty_toStr(int v, const char **out) __asm__("FUN_08062718");
int VCardParam_toStr(int v, const char **out) __asm__("FUN_08062734");

int PbCat_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, pbCatTab);
}

int PhoneVendor_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, phoneVendorTab);
}

int PhoneModel_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, phoneModelTab);
}

int EvStatus_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, evStatusTab);
}

int VCardClass_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, vCardClassTab);
}

int Codec_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, codecTab);
}

int BssOppclient_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, bssOppclientTab);
}

int DaObject_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, daObjectTab);
}

int OppObjtype_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, oppObjtypeTab);
}

int BssPbapFormat_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, bssPbapFormatTab);
}

int VCardToken_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, vCardTokenTab);
}

int VCardProperty_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, vCardPropertyTab);
}

int VCardParam_toStr(int v, const char **out)
{
    return DataAccess_enumToStr(v, out, vCardParamTab);
}
