/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern int guard08f649ac __asm__("d_09a5c494");
extern int obj08f649ac[] __asm__("d_09d7697c");
extern int var08f649ac_9a5c498 __asm__("d_09a5c498");
extern const char str08f649ac_9930ad4[] __asm__("s_09930ad4");
extern int var08f649ac_9a5c49c __asm__("d_09a5c49c");
extern const char str08f649ac_9930b30[] __asm__("s_09930b30");
int *get08f649ac() __asm__("FUN_08f649ac");

int *get08f649ac()
{
    if (!guard08f649ac) {
        var08f649ac_9a5c498 = (int)str08f649ac_9930ad4;
        var08f649ac_9a5c49c = (int)str08f649ac_9930b30;
        obj08f649ac[0] = 27;
        obj08f649ac[1] = 9;
        obj08f649ac[2] = 0;
        obj08f649ac[3] = 23;
        obj08f649ac[6] = (int)str08f649ac_9930ad4;
        obj08f649ac[7] = (int)str08f649ac_9930b30;
        obj08f649ac[4] = 10;
        obj08f649ac[5] = 0;
        guard08f649ac = 1;
    }
    return obj08f649ac;
}

