/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern unsigned char btvnd_cmdData[] __asm__("d_083d3633");
extern const unsigned char btvnd_cfgData[] __asm__("d_083b7444");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_coreQueue(unsigned short op, unsigned char f, void *m, int now) __asm__("FUN_081ea4c4");
int btvnd_sendCfg(void) __asm__("FUN_08213900");

int btvnd_sendCfg(void)
{
    bt_memcpy(btvnd_cmdData, btvnd_cfgData, 21);
    return bt_coreQueue(0xfc0a, 21, btvnd_cmdData - 11, 1);
}
