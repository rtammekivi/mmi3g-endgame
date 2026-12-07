/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern int guard0906d7f8 __asm__("d_09a5ccb0");
extern int obj0906d7f8[] __asm__("d_09d7e158");
extern int var0906d7f8_9a5ccb4 __asm__("d_09a5ccb4");
extern const char str0906d7f8_998beec[] __asm__("s_0998beec");
extern int var0906d7f8_9a5ccb8 __asm__("d_09a5ccb8");
extern const char str0906d7f8_998bef4[] __asm__("s_0998bef4");
int *get0906d7f8() __asm__("FUN_0906d7f8");

int *get0906d7f8()
{
    if (!guard0906d7f8) {
        var0906d7f8_9a5ccb4 = (int)str0906d7f8_998beec;
        var0906d7f8_9a5ccb8 = (int)str0906d7f8_998bef4;
        obj0906d7f8[0] = 3;
        obj0906d7f8[2] = 0;
        obj0906d7f8[1] = 2;
        obj0906d7f8[3] = 2;
        obj0906d7f8[6] = (int)str0906d7f8_998beec;
        obj0906d7f8[7] = (int)str0906d7f8_998bef4;
        obj0906d7f8[4] = 2;
        obj0906d7f8[5] = 0;
        guard0906d7f8 = 1;
    }
    return obj0906d7f8;
}

