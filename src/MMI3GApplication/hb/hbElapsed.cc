/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char operatingSystemFile[] __asm__("s_093d8008");

unsigned long long hbElapsed(unsigned long long start) __asm__("FUN_08096730");

unsigned long long hbElapsed(unsigned long long start)
{
    unsigned long long now = hbClockTime(0);
    if (!(start > now))
        return now - start;
    hbAssertFailed(50, operatingSystemFile);
    return 0;
}
