/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

struct resmap {
    int from;
    int to;
};

int SMS_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08097940");
int SMS_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_080979a0");

extern const struct resmap phoneResultMap[8] __asm__("d_082adc30");
extern const struct enumtab smsResultTab[] __asm__("d_082adbe0");
extern const struct enumtab phoneSmsstatusTab[] __asm__("d_082adbb8");
extern const struct enumtab smsBoolTab[] __asm__("d_082adba0");
extern const struct enumtab smsStorageTab[] __asm__("d_082adb78");
extern const struct enumtab phoneSmsStorageTab[] __asm__("d_082adb40");
extern const struct enumtab smsAccessTab[] __asm__("d_082adb18");
extern const struct enumtab phoneResultTab[] __asm__("d_082adad0");
extern const struct enumtab smsAvailTab[] __asm__("d_082adaa8");
extern const struct enumtab phoneSimstateTab[] __asm__("d_082ada78");
extern const struct enumtab phoneLockstateTab[] __asm__("d_082ada28");
extern const struct enumtab smsStorageInfoTab[] __asm__("d_082ada00");
extern const struct enumtab phoneCallstateTab[] __asm__("d_082ad9c0");
extern const struct enumtab smsDeleteTab[] __asm__("d_082ad9a0");
extern const struct enumtab phoneSmsMemstateTab[] __asm__("d_082ad978");
extern const struct enumtab smsMemstateTab[] __asm__("d_082ad950");

int SmsResult_toStr(int v, const char **out) __asm__("FUN_080979d8");
int PhoneSmsstatus_fromStr(const char *s, int *out) __asm__("FUN_080979f4");
int PhoneSmsstatus_toStr(int v, const char **out) __asm__("FUN_08097a10");
int SmsBool_fromStr(const char *s, int *out) __asm__("FUN_08097a2c");
int SmsBool_toStr(int v, const char **out) __asm__("FUN_08097a48");
int SmsStorage_fromStr(const char *s, int *out) __asm__("FUN_08097a64");
int SmsStorage_toStr(int v, const char **out) __asm__("FUN_08097a80");
int PhoneSmsStorage_fromStr(const char *s, int *out) __asm__("FUN_08097a9c");
int PhoneSmsStorage_toStr(int v, const char **out) __asm__("FUN_08097ab8");
int SmsAccess_toStr(int v, const char **out) __asm__("FUN_08097ad4");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");
int SmsAvail_toStr(int v, const char **out) __asm__("FUN_08097b0c");
int PhoneSimstate_fromStr(const char *s, int *out) __asm__("FUN_08097b28");
int PhoneLockstate_fromStr(const char *s, int *out) __asm__("FUN_08097b44");
int SMS_FromPhoneResult(int r) __asm__("FUN_08097b60");
int SmsStorageInfo_toStr(int v, const char **out) __asm__("FUN_08097b98");
int PhoneCallstate_fromStr(const char *s, int *out) __asm__("FUN_08097bb4");
int SmsDelete_fromStr(const char *s, int *out) __asm__("FUN_08097bd0");
int PhoneSmsMemstate_fromStr(const char *s, int *out) __asm__("FUN_08097bec");
int SmsMemstate_toStr(int v, const char **out) __asm__("FUN_08097c08");

int SmsResult_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsResultTab);
}

int PhoneSmsstatus_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneSmsstatusTab);
}

int PhoneSmsstatus_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, phoneSmsstatusTab);
}

int SmsBool_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, smsBoolTab);
}

int SmsBool_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsBoolTab);
}

int SmsStorage_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, smsStorageTab);
}

int SmsStorage_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsStorageTab);
}

int PhoneSmsStorage_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneSmsStorageTab);
}

int PhoneSmsStorage_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, phoneSmsStorageTab);
}

int SmsAccess_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsAccessTab);
}

int PhoneResult_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneResultTab);
}

int SmsAvail_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsAvailTab);
}

int PhoneSimstate_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneSimstateTab);
}

int PhoneLockstate_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneLockstateTab);
}

int SMS_FromPhoneResult(int r)
{
    int ret = 5;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (r == phoneResultMap[i].from) {
            ret = phoneResultMap[i].to;
            i = 8;
        }
    }
    return ret;
}

int SmsStorageInfo_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsStorageInfoTab);
}

int PhoneCallstate_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneCallstateTab);
}

int SmsDelete_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, smsDeleteTab);
}

int PhoneSmsMemstate_fromStr(const char *s, int *out)
{
    return SMS_enumFromStr(s, out, phoneSmsMemstateTab);
}

int SmsMemstate_toStr(int v, const char **out)
{
    return SMS_enumToStr(v, out, smsMemstateTab);
}
