/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssHfpInst {
    void *module;
    int id;
    int used;
    int f0c;
    void *io;
    char pad14[0x10c - 0x14];
    void *queue;
    char pad110[0x118 - 0x110];
};

struct BssHfp {
    void *owner;
    int f4;
    int f8;
    int count;
    int f10;
    void *codec;
    struct BssHfpInst *instances;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int MsgQueue_DeInit(void **queue) __asm__("FUN_08047900");
int io_close(void *io) __asm__("FUN_081d8098");
void BssHfp_RespondAllCalls(struct BssHfpInst *inst, int status) __asm__("FUN_081b53e8");

int BssHfp_DeInit(struct BssHfp **pm) __asm__("FUN_081b56d0");

int BssHfp_DeInit(struct BssHfp **pm)
{
    int ret = 0;
    struct BssHfp *m;
    int i;

    if (pm == 0 || (m = *pm) == 0)
        ret = 1;
    else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++) {
                struct BssHfpInst *inst;

                inst = &m->instances[i];
                BssHfp_RespondAllCalls(inst, 0);
                if (inst->queue != 0)
                    MsgQueue_DeInit(&inst->queue);
                if (inst->io != 0) {
                    io_close(inst->io);
                    inst->io = 0;
                }
                inst->id = 0;
                inst->used = 0;
                inst->module = 0;
            }
            internStarRec_PAL_free(m->instances);
            m->instances = 0;
        }
        StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        *pm = m;
    }
    return ret;
}
