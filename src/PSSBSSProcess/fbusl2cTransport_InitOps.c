/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbus_transportOps {
    void *init;
    void *deinit;
    void *open;
    void *close;
    void *write;
    void *receive;
};

void fbusl2cTransport_Init(void) __asm__("FUN_080c24ec");
void fbusl2cTransport_Deinit(void) __asm__("FUN_080c25cc");
void fbusl2cTransport_Open(void) __asm__("FUN_080c191c");
void fbusl2cTransport_Close(void) __asm__("FUN_080c19c4");
void fbusl2cTransport_Write(void) __asm__("FUN_080c1a1c");
void fbusl2cTransport_Receive(void) __asm__("FUN_080c2008");

void fbusl2cTransport_InitOps(struct fbus_transportOps *o) __asm__("FUN_080c18d8");

void fbusl2cTransport_InitOps(struct fbus_transportOps *o)
{
    if (o != 0) {
        o->init = fbusl2cTransport_Init;
        o->deinit = fbusl2cTransport_Deinit;
        o->open = fbusl2cTransport_Open;
        o->close = fbusl2cTransport_Close;
        o->write = fbusl2cTransport_Write;
        o->receive = fbusl2cTransport_Receive;
    }
}
