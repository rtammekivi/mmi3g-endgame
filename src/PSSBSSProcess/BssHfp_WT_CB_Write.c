/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssMsg {
    void (*fn)(void *arg);
    void *arg;
};

struct BssHfpWrite {
    void *resp;
    int len;
    char *buf;
};

struct BssHfpIoBuf {
    char *buf;
    int len;
};

struct BssHfpInst {
    char pad00[0xc0];
    struct BssHfpWrite write;
    char padcc[0x110 - 0xcc];
    struct BssHfpIoBuf out;
};

void BssHfp_DoWrite(struct BssHfpInst *inst) __asm__("FUN_081b52e8");

void BssHfp_WT_CB_Write(struct BssMsg *m) __asm__("FUN_081b6f44");

void BssHfp_WT_CB_Write(struct BssMsg *m)
{
    struct BssHfpInst *inst = m->arg;

    if (inst != 0) {
        inst->out.len = inst->write.len;
        inst->out.buf = inst->write.buf;
        BssHfp_DoWrite(inst);
    }
}
