/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char name0877f490[] __asm__("s_095ede6c");
void *open0877f490(const char *n) __asm__("FUN_0918547c");
void use0877f490(void *h, int a) __asm__("FUN_09185854");
void close0877f490(void *h) __asm__("FUN_091854c0");
int f0877f490() __asm__("FUN_0877f490");

int f0877f490()
{
    void *h = open0877f490(name0877f490);
    if (h) {
        use0877f490(h, 0);
        close0877f490(h);
    }
    return 0;
}
