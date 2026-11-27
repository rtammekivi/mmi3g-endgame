/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct RemoteCtrl {
    char pad0[0x24];
    const char *addr;
    char pad28[0x5b4 - 0x28];
    int seq;
};

int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
struct GCFStruct *RemoteCtrl_GetGcfStruct(struct RemoteCtrl *rc, const char *dst) __asm__("FUN_080fd19c");

struct GCFStruct *RemoteCtrl_GetGcfStruct(struct RemoteCtrl *rc, const char *dst)
{
    struct GCFStruct *gcf = 0;
    int failed = 0;

    if (rc->addr == 0) {
        failed = 1;
    } else if (GCFStruct_Init(&gcf) != 0) {
        failed = 1;
    } else {
        gcf->type = 1;
        rc->seq++;
        gcf->seq = rc->seq;
        if (GCFStruct_AddGCFAddr(&gcf->src, rc->addr) != 0)
            failed = 1;
        else if (GCFStruct_AddGCFAddr(&gcf->dst, dst) != 0)
            failed = 1;
    }
    if (failed && gcf != 0) {
        GCFStruct_FreeGCFStruct(gcf);
        gcf = 0;
    }
    return gcf;
}
