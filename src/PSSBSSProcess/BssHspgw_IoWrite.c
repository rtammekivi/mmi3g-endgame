/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHspgwInst {
    int id;
    int f04;
    int f08;
    void *f0c;
    void *io;
};

struct BssHspgwIoMsg {
    int type;
    int f04;
    int f08;
};

int io_write(void *io, struct BssHspgwIoMsg *msg, int flags) __asm__("FUN_081d80c0");

int BssHspgw_IoWrite(struct BssHspgwInst *inst) __asm__("FUN_081b7e6c");

int BssHspgw_IoWrite(struct BssHspgwInst *inst)
{
    struct BssHspgwIoMsg msg;

    msg.type = 3;
    return io_write(inst->io, &msg, 0) >= 0;
}
