/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: gmtime_r=0x0804a304 __udivdi3_i4=0x0804c428 */

extern const char s_file[] __asm__("s_094f3f74");

typedef unsigned time_t;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    long tm_gmtoff;
    const char *tm_zone;
};

extern "C" struct tm *gmtime_r(const time_t *time, struct tm *result);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
time_t currentTime(time_t *time) __asm__("FUN_08555b8c");
void updateTimezone() __asm__("FUN_08555c68");
unsigned long long currentNanoseconds(int clock) __asm__("FUN_080807f0");

extern int timezoneOffset __asm__("d_09a611e4");

class CHBEZPlusSlim {
public:
    int getTime(int *year, int *month, int *day, int *hour, int *minute, int *second, int *millisecond)
        __asm__("FUN_083c4a00");
    int getTimezone() __asm__("FUN_083c4b0c");
    unsigned getMilliseconds() __asm__("FUN_083c4b4c");
};

int CHBEZPlusSlim::getTime(int *year, int *month, int *day, int *hour, int *minute, int *second, int *millisecond)
{
    time_t now = 0;
    int result = -1;
    now = currentTime(0);
    if (!year) {
        hbAssertFailed(52, s_file);
    } else if (!month) {
        hbAssertFailed(53, s_file);
    } else if (!day) {
        hbAssertFailed(54, s_file);
    } else if (!hour) {
        hbAssertFailed(55, s_file);
    } else if (!minute) {
        hbAssertFailed(56, s_file);
    } else if (!second) {
        hbAssertFailed(57, s_file);
    } else if (!millisecond) {
        hbAssertFailed(58, s_file);
    } else {
        struct tm local;
        if (gmtime_r(&now, &local)) {
            *year = local.tm_year + 1900;
            *month = local.tm_mon;
            *day = local.tm_mday;
            *hour = local.tm_hour;
            *minute = local.tm_min;
            *second = local.tm_sec;
            *millisecond = 0;
            result = 0;
        }
    }
    return result;
}

int CHBEZPlusSlim::getTimezone()
{
    updateTimezone();
    return timezoneOffset / 60;
}

unsigned CHBEZPlusSlim::getMilliseconds()
{
    return currentNanoseconds(0) / 1000000;
}
