/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_ctx {
    char pad0[24];
    int x24;

    bool active() __asm__("FUN_082011a0");
    int play(int a, int b, int c, int d, int e) __asm__("FUN_082039a0");
    int resume() __asm__("FUN_081ffb20");
};

int gi_ctx::resume()
{
    if (__builtin_expect(!active(), 0))
        return 0x80000049;
    return play(0, 0, 0, x24, 0);
}
