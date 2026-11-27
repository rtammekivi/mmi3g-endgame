/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

struct resmap {
    int from;
    int to;
};

int DeviceData_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08089a68");
int DeviceData_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_08089ac8");

extern const struct resmap phoneResultMap[7] __asm__("d_0829a63c");
extern const struct enumtab ddResultTab[] __asm__("d_0829a5d4");
extern const struct enumtab pbCatTab[] __asm__("d_0829a3ec");
extern const struct enumtab ddStorageTab[] __asm__("d_0829a36c");
extern const struct enumtab phoneResultTab[] __asm__("d_0829a32c");
extern const struct enumtab pbTypeTab[] __asm__("d_0829a2c4");
extern const struct enumtab ddAvailTab[] __asm__("d_0829a29c");
extern const struct enumtab phoneSimstateTab[] __asm__("d_0829a26c");
extern const struct enumtab phoneLockstateTab[] __asm__("d_0829a21c");
extern const struct enumtab bssIrmcTab[] __asm__("d_0829a194");
extern const struct enumtab daResultTab[] __asm__("d_0829a144");
extern const struct enumtab dmlMgrResultTab[] __asm__("d_0829a104");
extern const struct enumtab bssGapErrorTab[] __asm__("d_0829a0dc");
extern const struct enumtab bssFbusTab[] __asm__("d_0829a0bc");
extern const struct enumtab protocolTab[] __asm__("d_0829a064");
extern const struct enumtab transportTab[] __asm__("d_0829a04c");
extern const struct enumtab daStatusTab[] __asm__("d_0829a024");
extern const struct enumtab vCardClassTab[] __asm__("d_08299ffc");
extern const struct enumtab bssPbapTab[] __asm__("d_08299f74");
extern const struct enumtab ddStorageInfoTab[] __asm__("d_08299f34");
extern const struct enumtab telTypeTab[] __asm__("d_08299eb4");

int DdResult_toStr(int v, const char **out) __asm__("FUN_08089b00");
int PbCat_fromStr(const char *s, int *out) __asm__("FUN_08089b1c");
int PbCat_toStr(int v, const char **out) __asm__("FUN_08089b38");
int DdStorage_fromStr(const char *s, int *out) __asm__("FUN_08089b54");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_08089ba8");
int PbType_toStr(int v, const char **out) __asm__("FUN_08089bc4");
int DdAvail_toStr(int v, const char **out) __asm__("FUN_08089be0");
int PhoneSimstate_fromStr(const char *s, int *out) __asm__("FUN_08089bfc");
int PhoneLockstate_fromStr(const char *s, int *out) __asm__("FUN_08089c18");
int DeviceData_FromPhoneResult(int r) __asm__("FUN_08089c34");
int BssIrmc_fromStr(const char *s, int *out) __asm__("FUN_08089c6c");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_08089c88");
int DmlMgrResult_fromStr(const char *s, int *out) __asm__("FUN_08089ca4");
int BssGapError_fromStr(const char *s, int *out) __asm__("FUN_08089cc0");
int BssFbus_fromStr(const char *s, int *out) __asm__("FUN_08089cdc");
int Protocol_fromStr(const char *s, int *out) __asm__("FUN_08089cf8");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");
int Transport_toStr(int v, const char **out) __asm__("FUN_08089d30");
int DaStatus_fromStr(const char *s, int *out) __asm__("FUN_08089d4c");
int VCardClass_fromStr(const char *s, int *out) __asm__("FUN_08089d68");
int BssPbap_fromStr(const char *s, int *out) __asm__("FUN_08089d84");
int DdStorageInfo_toStr(int v, const char **out) __asm__("FUN_08089da0");
int TelType_fromStr(const char *s, int *out) __asm__("FUN_08089dbc");

int DdResult_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, ddResultTab);
}

int PbCat_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, pbCatTab);
}

int PbCat_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, pbCatTab);
}

int DdStorage_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, ddStorageTab);
}

int DdStorage_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, ddStorageTab);
}

int PhoneResult_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneResultTab);
}

int PbType_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, pbTypeTab);
}

int PbType_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, pbTypeTab);
}

int DdAvail_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, ddAvailTab);
}

int PhoneSimstate_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneSimstateTab);
}

int PhoneLockstate_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneLockstateTab);
}

int DeviceData_FromPhoneResult(int r)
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
    return DeviceData_enumFromStr(s, out, bssIrmcTab);
}

int DaResult_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, daResultTab);
}

int DmlMgrResult_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, dmlMgrResultTab);
}

int BssGapError_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, bssGapErrorTab);
}

int BssFbus_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, bssFbusTab);
}

int Protocol_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, protocolTab);
}

int Protocol_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, protocolTab);
}

int Transport_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, transportTab);
}

int DaStatus_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, daStatusTab);
}

int VCardClass_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, vCardClassTab);
}

int BssPbap_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, bssPbapTab);
}

int DdStorageInfo_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, ddStorageInfoTab);
}

int TelType_fromStr(const char *s, int *out)
{
    int ret = DeviceData_enumFromStr(s, out, telTypeTab);

    if (ret != 0) {
        if (out != 0) {
            *out = 0;
            ret = 0;
        } else
            ret = 1;
    }
    return ret;
}
