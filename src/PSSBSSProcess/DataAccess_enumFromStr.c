/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DataAccess_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08062750");

extern const struct enumtab pbapFormatTab[] __asm__("d_08265098");
extern const struct enumtab vCardParamTab[] __asm__("d_082650b8");
extern const struct enumtab vCardPropertyTab[] __asm__("d_08265300");
extern const struct enumtab vCardTokenTab[] __asm__("d_08265450");
extern const struct enumtab entryTypeTab[] __asm__("d_08265478");
extern const struct enumtab bssPbapTab[] __asm__("d_08265490");
extern const struct enumtab xonXoffTab[] __asm__("d_08265530");
extern const struct enumtab bssOppclientTab[] __asm__("d_08265598");
extern const struct enumtab bssOppPullcompleteStatusTab[] __asm__("d_082655c0");
extern const struct enumtab bssPbftpTab[] __asm__("d_082655d8");
extern const struct enumtab bssIrmcTab[] __asm__("d_08265660");
extern const struct enumtab readErrorTab[] __asm__("d_08265700");
extern const struct enumtab writeErrorTab[] __asm__("d_08265728");
extern const struct enumtab daBtserviceTab[] __asm__("d_08265a88");
extern const struct enumtab pbTypeTab[] __asm__("d_08265ad0");

int PbapFormat_fromStr(const char *s, int *out) __asm__("FUN_080627b0");
int VCardParam_fromStr(const char *s, int *out) __asm__("FUN_080627cc");
int VCardProperty_fromStr(const char *s, int *out) __asm__("FUN_080627e8");
int VCardToken_fromStr(const char *s, int *out) __asm__("FUN_08062804");
int EntryType_fromStr(const char *s, int *out) __asm__("FUN_08062820");
int BssPbap_fromStr(const char *s, int *out) __asm__("FUN_0806283c");
int XonXoff_fromStr(const char *s, int *out) __asm__("FUN_08062858");
int BssOppclient_fromStr(const char *s, int *out) __asm__("FUN_08062874");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_08062890");
int BssPbftp_fromStr(const char *s, int *out) __asm__("FUN_080628ac");
int BssIrmc_fromStr(const char *s, int *out) __asm__("FUN_080628c8");
int ReadError_fromStr(const char *s, int *out) __asm__("FUN_080628e4");
int WriteError_fromStr(const char *s, int *out) __asm__("FUN_08062900");
int DaBtservice_fromStr(const char *s, int *out) __asm__("FUN_0806291c");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_08062938");

int PbapFormat_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, pbapFormatTab);
}

int VCardParam_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, vCardParamTab);
}

int VCardProperty_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, vCardPropertyTab);
}

int VCardToken_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, vCardTokenTab);
}

int EntryType_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, entryTypeTab);
}

int BssPbap_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, bssPbapTab);
}

int XonXoff_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, xonXoffTab);
}

int BssOppclient_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, bssOppclientTab);
}

int BssOppPullcompleteStatus_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, bssOppPullcompleteStatusTab);
}

int BssPbftp_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, bssPbftpTab);
}

int BssIrmc_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, bssIrmcTab);
}

int ReadError_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, readErrorTab);
}

int WriteError_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, writeErrorTab);
}

int DaBtservice_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, daBtserviceTab);
}

int PbType_fromStr(const char *s, int *out)
{
    return DataAccess_enumFromStr(s, out, pbTypeTab);
}
