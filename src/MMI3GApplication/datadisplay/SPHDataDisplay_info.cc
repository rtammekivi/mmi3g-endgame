/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern int guard091724d4 __asm__("d_09a5cf0c");
extern int obj091724d4[] __asm__("d_09d80918");
extern int var091724d4_9a5cf10 __asm__("d_09a5cf10");
extern int var091724d4_9a5cf14 __asm__("d_09a5cf14");
extern const char str091724d4_99d5810[] __asm__("d_099d5810");
extern const char str091724d4_99d5814[] __asm__("d_099d5814");
int *get091724d4() __asm__("FUN_091724d4");

int *get091724d4()
{
    if (!guard091724d4) {
        var091724d4_9a5cf10 = (int)str091724d4_99d5810;
        var091724d4_9a5cf14 = (int)str091724d4_99d5814;
        obj091724d4[0] = 14;
        obj091724d4[1] = 1;
        obj091724d4[2] = 7;
        obj091724d4[3] = 1;
        obj091724d4[6] = var091724d4_9a5cf10;
        obj091724d4[7] = var091724d4_9a5cf14;
        obj091724d4[4] = 1;
        obj091724d4[5] = 0;
        guard091724d4 = 1;
    }
    return obj091724d4;
}
