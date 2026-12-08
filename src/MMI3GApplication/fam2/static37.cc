/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void evInit(const void *, const void *) __asm__("FUN_08084d7e");
void evFini(const void *) __asm__("FUN_08084da2");

extern char o0854b43c[] __asm__("d_09cdfeb6");
extern char s0854b43c[] __asm__("d_09a6b5e8");
void staticInit0854b43c(int initialize, int priority) __asm__("FUN_0854b438");

void staticInit0854b43c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evInit(o0854b43c, s0854b43c);
    g = priority == k && initialize == 0;
    if (int c = g)
        evFini(o0854b43c);
}

extern char o0854eb5c[] __asm__("d_09cdff12");
extern char s0854eb5c[] __asm__("d_09a6b5e8");
void staticInit0854eb5c(int initialize, int priority) __asm__("FUN_0854eb58");

void staticInit0854eb5c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evInit(o0854eb5c, s0854eb5c);
    g = priority == k && initialize == 0;
    if (int c = g)
        evFini(o0854eb5c);
}

extern char o0855177c[] __asm__("d_09cdffca");
extern char s0855177c[] __asm__("d_09a6b5e8");
void staticInit0855177c(int initialize, int priority) __asm__("FUN_08551778");

void staticInit0855177c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        evInit(o0855177c, s0855177c);
    g = priority == k && initialize == 0;
    if (int c = g)
        evFini(o0855177c);
}

