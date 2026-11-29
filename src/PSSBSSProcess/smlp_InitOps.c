/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_ops {
    void *init;
    void *deinit;
    void *open;
    void *close;
    void *write;
    void *receive;
};

void smlp_Init(void) __asm__("FUN_080b1c30");
void smlp_Deinit(void) __asm__("FUN_080b1cc8");
void smlp_Open(void) __asm__("FUN_080b1d0c");
void smlp_Close(void) __asm__("FUN_080b1d84");
void smlp_Write(void) __asm__("FUN_080b1e44");
void smlp_Receive(void) __asm__("FUN_080b2200");

void smlp_InitOps(struct smlp_ops *o) __asm__("FUN_080b1bb4");

void smlp_InitOps(struct smlp_ops *o)
{
    if (o != 0) {
        o->init = smlp_Init;
        o->deinit = smlp_Deinit;
        o->open = smlp_Open;
        o->close = smlp_Close;
        o->write = smlp_Write;
        o->receive = smlp_Receive;
    }
}
