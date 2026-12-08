/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
extern char x08640da8[] __asm__("d_09ce361c");
extern const char s08640da8[] __asm__("s_095b0838");
void i08640da8(char *, const char *) __asm__("FUN_08078040");
void d08640da8(char *) __asm__("FUN_08077774");
void staticInit08640da8(int initialize, int priority) __asm__("FUN_08640da8");

void staticInit08640da8(int initialize, int priority)
{
    int k = 0xffff;
    int g;
    g = priority == k && initialize == 1;
    if (int c = g)
        i08640da8(x08640da8, s08640da8);
    g = priority == k && initialize == 0;
    if (int c = g)
        d08640da8(x08640da8);
}
