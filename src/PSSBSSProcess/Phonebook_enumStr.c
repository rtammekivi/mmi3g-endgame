/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

struct resmap {
    int from;
    int to;
};

int Phonebook_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_0805c3f8");
int Phonebook_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_0805c458");

extern const struct resmap phoneResultMap[7] __asm__("d_08259160");
extern const struct enumtab pbResultTab[] __asm__("d_08259110");
extern const struct enumtab pbCatTab[] __asm__("d_08258f28");
extern const struct enumtab pbStorageTab[] __asm__("d_08258ee8");
extern const struct enumtab pbAccessTab[] __asm__("d_08258ed0");
extern const struct enumtab phoneResultTab[] __asm__("d_08258e90");
extern const struct enumtab pbTypeTab[] __asm__("d_08258e20");
extern const struct enumtab pbAvailTab[] __asm__("d_08258e08");
extern const struct enumtab phoneSimstateTab[] __asm__("d_08258dd8");
extern const struct enumtab dbResultTab[] __asm__("d_08258d98");
extern const struct enumtab bssIrmcTab[] __asm__("d_08258d10");
extern const struct enumtab daResultTab[] __asm__("d_08258cc8");
extern const struct enumtab evStatusTab[] __asm__("d_08258ca8");
extern const struct enumtab dmlMgrResultTab[] __asm__("d_08258c68");
extern const struct enumtab bssFbusTab[] __asm__("d_08258c48");
extern const struct enumtab protocolTab[] __asm__("d_08258c00");
extern const struct enumtab transportTab[] __asm__("d_08258be8");
extern const struct enumtab daStatusTab[] __asm__("d_08258bc0");
extern const struct enumtab vCardClassTab[] __asm__("d_08258b98");
extern const struct enumtab bssPbapTab[] __asm__("d_08258b10");
extern const struct enumtab phoneCallstateTab[] __asm__("d_08258ad0");

int PbResult_toStr(int v, const char **out) __asm__("FUN_0805c490");
int PbCat_fromStr(const char *s, int *out) __asm__("FUN_0805c4ac");
int PbCat_toStr(int v, const char **out) __asm__("FUN_0805c4c8");
int PbStorage_fromStr(const char *s, int *out) __asm__("FUN_0805c4e4");
int PbStorage_toStr(int v, const char **out) __asm__("FUN_0805c500");
int PbAccess_toStr(int v, const char **out) __asm__("FUN_0805c51c");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_0805c538");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_0805c554");
int PbType_toStr(int v, const char **out) __asm__("FUN_0805c570");
int PbAvail_toStr(int v, const char **out) __asm__("FUN_0805c58c");
int PhoneSimstate_fromStr(const char *s, int *out) __asm__("FUN_0805c5a8");
int DbResult_fromStr(const char *s, int *out) __asm__("FUN_0805c5c4");
int Phonebook_FromPhoneResult(int r) __asm__("FUN_0805c5e0");
int BssIrmc_fromStr(const char *s, int *out) __asm__("FUN_0805c618");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_0805c634");
int EvStatus_fromStr(const char *s, int *out) __asm__("FUN_0805c650");
int DmlMgrResult_fromStr(const char *s, int *out) __asm__("FUN_0805c66c");
int BssFbus_fromStr(const char *s, int *out) __asm__("FUN_0805c688");
int Protocol_fromStr(const char *s, int *out) __asm__("FUN_0805c6a4");
int Transport_toStr(int v, const char **out) __asm__("FUN_0805c6c0");
int DaStatus_fromStr(const char *s, int *out) __asm__("FUN_0805c6dc");
int VCardClass_fromStr(const char *s, int *out) __asm__("FUN_0805c6f8");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_0805c714");
int BssPbap_fromStr(const char *s, int *out) __asm__("FUN_0805c730");
int PhoneCallstate_fromStr(const char *s, int *out) __asm__("FUN_0805c74c");

int PbResult_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbResultTab);
}

int PbCat_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, pbCatTab);
}

int PbCat_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbCatTab);
}

int PbStorage_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, pbStorageTab);
}

int PbStorage_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbStorageTab);
}

int PbAccess_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbAccessTab);
}

int PhoneResult_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, phoneResultTab);
}

int PbType_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, pbTypeTab);
}

int PbType_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbTypeTab);
}

int PbAvail_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, pbAvailTab);
}

int PhoneSimstate_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, phoneSimstateTab);
}

int DbResult_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, dbResultTab);
}

int Phonebook_FromPhoneResult(int r)
{
    int ret = 5;
    unsigned int i;

    for (i = 0; i < 7; i++) {
        if (r == phoneResultMap[i].from) {
            ret = phoneResultMap[i].to;
            i = 7;
        }
    }
    return ret;
}

int BssIrmc_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, bssIrmcTab);
}

int DaResult_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, daResultTab);
}

int EvStatus_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, evStatusTab);
}

int DmlMgrResult_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, dmlMgrResultTab);
}

int BssFbus_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, bssFbusTab);
}

int Protocol_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, protocolTab);
}

int Transport_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, transportTab);
}

int DaStatus_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, daStatusTab);
}

int VCardClass_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, vCardClassTab);
}

int VCardClass_toStr(int v, const char **out)
{
    return Phonebook_enumToStr(v, out, vCardClassTab);
}

int BssPbap_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, bssPbapTab);
}

int PhoneCallstate_fromStr(const char *s, int *out)
{
    return Phonebook_enumFromStr(s, out, phoneCallstateTab);
}
