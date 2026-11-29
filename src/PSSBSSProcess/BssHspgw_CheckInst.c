/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHspgwInst {
    int id;
    int f04;
    int f08;
    void *f0c;
    void *f10;
};

int BssHspgw_CheckInst(void *self, struct BssHspgwInst *inst, int id) __asm__("FUN_081b7a28");

int BssHspgw_CheckInst(void *self, struct BssHspgwInst *inst, int id)
{
    int ret = 0;

    if (id != inst->id || inst->f0c == 0 || inst->f10 == 0)
        ret = 1;
    return ret;
}
