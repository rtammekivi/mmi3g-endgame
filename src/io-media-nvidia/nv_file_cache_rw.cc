/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fc_Cache {
    int read() __asm__("FUN_0824adc0");
    int write() __asm__("FUN_0824ade0");
};

int fc_Cache::read()
{
    return 1;
}

int fc_Cache::write()
{
    return 0;
}
