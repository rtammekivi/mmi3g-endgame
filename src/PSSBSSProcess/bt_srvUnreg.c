/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int bt_srvRemove(unsigned char *srv) __asm__("FUN_081f7044");

int bt_srvUnreg(unsigned char *srv) __asm__("FUN_081f392c");

int bt_srvUnreg(unsigned char *srv)
{
    if (srv == 0)
        return 18;
    return bt_srvRemove(srv);
}
