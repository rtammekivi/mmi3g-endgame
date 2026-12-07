/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern int guard089bde3c __asm__("d_09a504ac");
extern int obj089bde3c[] __asm__("d_09d08ad8");
extern int va089bde3c __asm__("d_09a504b0");
extern int vb089bde3c __asm__("d_09a504b4");
extern const char sa089bde3c[] __asm__("s_0971b7e0");
extern const char sb089bde3c[] __asm__("s_0971b81c");
int *get089bde3c() __asm__("FUN_089bde3c");
int *get089bde3c()
{
    if (!guard089bde3c) {
        va089bde3c = (int)sa089bde3c;
        vb089bde3c = (int)sb089bde3c;
        obj089bde3c[0] = 3;
        obj089bde3c[1] = 4;
        obj089bde3c[2] = 4;
        obj089bde3c[3] = 15;
        obj089bde3c[6] = va089bde3c;
        obj089bde3c[7] = vb089bde3c;
        obj089bde3c[4] = 13;
        obj089bde3c[5] = 0;
        guard089bde3c = 1;
    }
    return obj089bde3c;
}
