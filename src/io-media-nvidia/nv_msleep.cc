/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: usleep=0x080451f8 */
extern "C" int usleep(unsigned us);

int hc_msleep(int ms) __asm__("FUN_0824ba40");
int hc_msleep(int ms)
{
    return usleep(ms * 1000);
}

int hc_stub0(void)
{
    return 0;
}

int hc_stub1(void)
{
    return 0;
}

void hc_stub2(void)
{
}

void hc_stub3(void) __asm__("FUN_0824bac0");
void hc_stub3(void)
{
}
