/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern void *irmc_config __asm__("d_083b8c90");

int irmc_init(void *cfg) __asm__("FUN_081de2dc");

int irmc_init(void *cfg)
{
    if (cfg == 0)
        return 3;
    irmc_config = cfg;
    return 0;
}
