/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
    int pad4;
    int seq;
    void *src;
    void *dst;
};

struct Dun {
    void *owner;
    char pad4[4];
    char addr[0x4c - 8];
    const char *codecName;
};

struct DunChannel {
    char name[0x40];
    int handle;
    char pad44[0x88 - 0x44];
    int readId;
};

int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern int dun_seq __asm__("d_083b7dd8");

extern const char msg_init[] __asm__("s_08354854");
extern const char msg_addr[] __asm__("s_0835487c");
extern const char str_handle[] __asm__("s_083548ac");
extern const char str_codec[] __asm__("s_083548b4");
extern const char msg_append[] __asm__("s_083548bc");
extern const char msg_send[] __asm__("s_083548ec");

int send_driver_rx_request(struct Dun *m, struct DunChannel *c) __asm__("FUN_08166c34");

int send_driver_rx_request(struct Dun *m, struct DunChannel *c)
{
    struct GCFStruct *gcf = 0;
    int ret = 0;

    if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_init);
        ret = -1;
    } else if (GCFStruct_AddGCFAddr(&gcf->dst, c->name) != 0 || GCFStruct_AddGCFAddr(&gcf->src, m->addr) != 0) {
        CDispatcher_SendError2Router(m->owner, msg_addr);
        ret = -1;
    } else {
        c->readId = dun_seq++;
        gcf->seq = c->readId;
        gcf->type = 1;
        if (GCFStruct_AppendIntFV(gcf, str_handle, c->handle) != 0 || GCFStruct_AppendIdentFV(gcf, str_codec, m->codecName) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_append);
            ret = -1;
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_send);
            ret = -1;
        }
        if (ret < 0 && gcf != 0) {
            GCFStruct_FreeGCFStruct(gcf);
            __asm__ volatile ("" : : "X" (ret));
        }
    }
    return ret;
}
