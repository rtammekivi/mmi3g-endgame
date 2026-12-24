/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/bt */
extern const char s_antennaOk[] __asm__("s_09a243fc");
extern const char s_antennaOpen[] __asm__("s_09a2440c");
extern const char s_antennaShort[] __asm__("s_09a24420");
extern const char s_antennaUnknown[] __asm__("s_09a24438");
extern const char s_antennaError[] __asm__("s_09a24450");
extern const char s_file[] __asm__("s_09a24470");
extern const char s_noValue[] __asm__("s_09a24484");
extern const char s_invalidStatus[] __asm__("s_09a2449c");
extern const char s_enabled[] __asm__("s_09a244ac");
extern const char s_unknown[] __asm__("s_09a244b8");
extern const char s_disabled[] __asm__("s_09a244c4");
extern const char s_unexpected[] __asm__("s_09a244d0");
extern const char s_invalid[] __asm__("s_09a244e8");
extern const char s_nameRequest[] __asm__("s_09a24518");
extern const char s_noRequest[] __asm__("s_09a24528");
extern const char s_profilesRequest[] __asm__("s_09a24530");
extern const char s_securityDisabled[] __asm__("s_09a24554");
extern const char s_level2[] __asm__("s_09a24560");
extern const char s_level3[] __asm__("s_09a2456c");
extern const char s_level3Encrypted[] __asm__("s_09a24584");
extern const char s_updated[] __asm__("s_09a245b4");
extern const char s_new[] __asm__("s_09a245c0");
extern const char s_deleted[] __asm__("s_09a245c8");
extern const char s_accessible[] __asm__("s_09a245d4");
extern const char s_notAccessible[] __asm__("s_09a245ec");
extern const char s_connectable[] __asm__("s_09a24600");

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

const char *antennaStatusName(int status) __asm__("FUN_093a4914");
const char *bluetoothStatusName(int status) __asm__("FUN_093a4984");
const char *inquiryModeName(int mode) __asm__("FUN_093a4a1c");
const char *securityModeName(int mode) __asm__("FUN_093a4a74");
const char *deviceListUpdateName(int type) __asm__("FUN_093a4b1c");
const char *accessibleModeName(int mode) __asm__("FUN_093a4b78");

const char *antennaStatusName(int status)
{
    switch (status) {
    case 0:
        return s_antennaOk;
    case 1:
        return s_antennaOpen;
    case 2:
        return s_antennaShort;
    case 4:
        return s_antennaUnknown;
    case 3:
        return s_antennaError;
    default:
        hbCheckFailed(39, s_file, s_noValue);
        return s_invalidStatus;
    }
}

const char *bluetoothStatusName(int status)
{
    switch (status) {
    case 0:
        return s_unknown;
    case 1:
        return s_enabled;
    case 2:
        return s_disabled;
    default:
        hbCheckFailed(58, s_file, s_unexpected);
        return s_invalid;
    }
}

const char *inquiryModeName(int mode)
{
    switch (mode) {
    case 0:
        return s_noRequest;
    case 1:
        return s_nameRequest;
    case 2:
        return s_profilesRequest;
    default:
        hbCheckFailed(95, s_file, s_unexpected);
        return s_invalid;
    }
}

const char *securityModeName(int mode)
{
    switch (mode) {
    case 0:
        return s_securityDisabled;
    case 1:
        return s_level2;
    case 2:
        return s_level3;
    case 3:
        return s_level3Encrypted;
    default:
        hbCheckFailed(118, s_file, s_unexpected);
        return s_invalid;
    }
}

const char *deviceListUpdateName(int type)
{
    switch (type) {
    case 0:
        return s_new;
    case 1:
        return s_updated;
    case 2:
        return s_deleted;
    default:
        hbCheckFailed(155, s_file, s_unexpected);
        return s_invalid;
    }
}

const char *accessibleModeName(int mode)
{
    switch (mode) {
    case 0:
        return s_notAccessible;
    case 1:
        return s_accessible;
    case 2:
        return s_connectable;
    default:
        hbCheckFailed(175, s_file, s_unexpected);
        return s_invalid;
    }
}
