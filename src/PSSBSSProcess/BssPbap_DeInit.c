/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbapInst {
    void *module;
    int id;
    int used;
    int f0c;
    void *io;
    char pad[0xd24 - 0x14];
};

struct BssPbap {
    void *owner;
    int f4;
    int f8;
    int count;
    void *codec;
    struct BssPbapInst *instances;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
int io_close(void *io) __asm__("FUN_081d8098");
void BssPbap_RespondAllCalls(struct BssPbapInst *inst, int status) __asm__("FUN_081bb8b4");

int BssPbap_DeInit(struct BssPbap **pm) __asm__("FUN_081bbbd4");

int BssPbap_DeInit(struct BssPbap **pm)
{
    int ret = 0;
    struct BssPbap *m;
    int i;

    if (pm == 0 || (m = *pm) == 0)
        ret = 1;
    else {
        if (m->instances != 0) {
            for (i = 0; i < m->count; i++) {
                struct BssPbapInst *inst;

                inst = &m->instances[i];
                BssPbap_RespondAllCalls(inst, 0);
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
