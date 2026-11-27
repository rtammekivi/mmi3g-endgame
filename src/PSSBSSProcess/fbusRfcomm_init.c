/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern void *fbusRfcomm_config __asm__("d_083b8c34");

int fbusRfcomm_init(void *cfg) __asm__("FUN_081dd80c");

int fbusRfcomm_init(void *cfg)
{
    if (cfg == 0)
        return 3;
    fbusRfcomm_config = cfg;
    return 0;
}
