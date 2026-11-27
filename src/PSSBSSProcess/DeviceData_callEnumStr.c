/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DeviceData_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08089a68");
int DeviceData_enumToStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_08089ac8");

extern const struct enumtab photoTypeTab[] __asm__("d_08299dd4");
extern const struct enumtab phoneCallstateTab[] __asm__("d_08299d94");
extern const struct enumtab phoneReleasecauseTab[] __asm__("d_08299d4c");
extern const struct enumtab ddDeleteTab[] __asm__("d_08299d2c");
extern const struct enumtab ddOtTab[] __asm__("d_08299d0c");
extern const struct enumtab simserviceResultTab[] __asm__("d_08299cf4");
extern const struct enumtab phoneCtrlTab[] __asm__("d_08299cc4");
extern const struct enumtab bssPbftpTab[] __asm__("d_08299c3c");
extern const struct enumtab xonXoffTab[] __asm__("d_08299c24");

int PhotoType_fromStr(const char *s, int *out) __asm__("FUN_0808a0ec");
int PhoneCallstate_fromStr(const char *s, int *out) __asm__("FUN_0808a108");
int PhoneReleasecause_fromStr(const char *s, int *out) __asm__("FUN_0808a124");
int DdDelete_fromStr(const char *s, int *out) __asm__("FUN_0808a140");
int DdOt_fromStr(const char *s, int *out) __asm__("FUN_0808a15c");
int SimserviceResult_fromStr(const char *s, int *out) __asm__("FUN_0808a178");
int PhoneCtrl_fromStr(const char *s, int *out) __asm__("FUN_0808a194");
int BssPbftp_fromStr(const char *s, int *out) __asm__("FUN_0808a1b0");
int XonXoff_toStr(int v, const char **out) __asm__("FUN_0808a1cc");

int PhotoType_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, photoTypeTab);
}

int PhoneCallstate_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneCallstateTab);
}

int PhoneReleasecause_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneReleasecauseTab);
}

int DdDelete_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, ddDeleteTab);
}

int DdOt_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, ddOtTab);
}

int SimserviceResult_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, simserviceResultTab);
}

int PhoneCtrl_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, phoneCtrlTab);
}

int BssPbftp_fromStr(const char *s, int *out)
{
    return DeviceData_enumFromStr(s, out, bssPbftpTab);
}

int XonXoff_toStr(int v, const char **out)
{
    return DeviceData_enumToStr(v, out, xonXoffTab);
}
