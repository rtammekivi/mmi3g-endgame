/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbus_transportOps {
    void *init;
    void *deinit;
    void *open;
    void *close;
    void *write;
    void *receive;
};

void fbusTransport_Init(void) __asm__("FUN_080c3238");
void fbusTransport_Deinit(void) __asm__("FUN_080c26cc");
void fbusTransport_Open(void) __asm__("FUN_080c2778");
void fbusTransport_Close(void) __asm__("FUN_080c2820");
void fbusTransport_Write(void) __asm__("FUN_080c2878");
void fbusTransport_Receive(void) __asm__("FUN_080c2e68");

void fbusTransport_InitOps(struct fbus_transportOps *o) __asm__("FUN_080c2688");

void fbusTransport_InitOps(struct fbus_transportOps *o)
{
    if (o != 0) {
        o->init = fbusTransport_Init;
        o->deinit = fbusTransport_Deinit;
        o->open = fbusTransport_Open;
        o->close = fbusTransport_Close;
        o->write = fbusTransport_Write;
        o->receive = fbusTransport_Receive;
    }
}
