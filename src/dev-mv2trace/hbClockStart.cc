/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_08046b08");
unsigned long long hbClockStart(unsigned long long *time) __asm__("FUN_0804cdb8");
extern int s_clockStarted __asm__("d_08051620");
extern unsigned long long s_clockStart __asm__("d_08051a2c");

unsigned long long hbClockStart(unsigned long long *time)
{
    if (!s_clockStarted) {
        hbClockTime(&s_clockStart);
        s_clockStarted = 1;
    }
    if (time)
        *time = s_clockStart;
    return s_clockStart;
}
