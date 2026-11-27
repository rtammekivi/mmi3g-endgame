/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern void *fbusL2cap_config __asm__("d_083b8c38");

int fbusL2cap_init(void *cfg) __asm__("FUN_081dd9c0");

int fbusL2cap_init(void *cfg)
{
    if (cfg == 0)
        return 3;
    fbusL2cap_config = cfg;
    return 0;
}
