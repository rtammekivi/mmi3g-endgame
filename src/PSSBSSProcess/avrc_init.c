/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern unsigned char avrc_glob[200] __asm__("d_083d5ea8");

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
unsigned char avct_init(void) __asm__("FUN_0821b070");

int avrc_reset(void) __asm__("FUN_0821f474");
int avrc_init(void) __asm__("FUN_0821f498");

int avrc_reset(void)
{
    bt_memset(avrc_glob, 0, sizeof(avrc_glob));
    return 1;
}

int avrc_init(void)
{
    int ret = avrc_reset();

    if (ret != 0)
        ret = avct_init();
    return ret;
}
