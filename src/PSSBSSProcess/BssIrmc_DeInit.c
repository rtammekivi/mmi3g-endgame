/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssIrmcInst {
    void *module;
    int id;
    int used;
    int f0c;
    void *io;
    char pad[0xb38 - 0x14];
};

struct BssIrmc {
    void *owner;
    int f4;
    int f8;
    int count;
    void *codec;
    struct BssIrmcInst *instances;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int io_close(void *io) __asm__("FUN_081d8098");
void BssIrmc_RespondAllCalls(struct BssIrmcInst *inst, int status) __asm__("FUN_081b987c");

int BssIrmc_DeInit(struct BssIrmc **pm) __asm__("FUN_081b9ab8");

int BssIrmc_DeInit(struct BssIrmc **pm)
{
    int ret = 0;
    struct BssIrmc *m;
    int i;

    if (pm == 0 || (m = *pm) == 0)
        ret = 1;
    else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++) {
                struct BssIrmcInst *inst;

                inst = &m->instances[i];
                BssIrmc_RespondAllCalls(inst, 0);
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
