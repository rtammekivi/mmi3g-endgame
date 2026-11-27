/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlc_cmd {
    char pad00[0x14];
    unsigned char type;
    char pad15[0x28 - 0x15];
    void *sub;
};

int smlc_CmdAlert(void *ctx, struct smlc_cmd *c) __asm__("FUN_080d8e74");
int smlc_CmdMap(void *ctx, struct smlc_cmd *c) __asm__("FUN_080c5f5c");
int smlc_CmdSync(void *ctx, struct smlc_cmd *c, unsigned short status) __asm__("FUN_080c5d8c");
int smlc_CmdItem(void *ctx, void *sub, unsigned short status) __asm__("FUN_080d8d2c");

int smlc_DispatchCmd(void *ctx, struct smlc_cmd *c, unsigned short status) __asm__("FUN_080c6020");

int smlc_DispatchCmd(void *ctx, struct smlc_cmd *c, unsigned short status)
{
    int ret = 1;

    switch (c->type) {
    case 16:
        ret = smlc_CmdAlert(ctx, c);
        break;
    case 25:
        ret = smlc_CmdSync(ctx, c, status);
        break;
    case 21:
        ret = smlc_CmdMap(ctx, c);
        break;
    case 22:
    case 23:
    case 24:
    case 42:
        ret = smlc_CmdItem(ctx, c->sub, status);
        break;
    }
    return ret;
}
