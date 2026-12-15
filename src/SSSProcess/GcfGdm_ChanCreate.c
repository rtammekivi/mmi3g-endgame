/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmChanOps {
    void *call;
    void *recv;
    void *send;
    void *timer;
    struct GdmData *ctx;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
int MsgQueue_Init(void **queue, int size);
int GCFParse_Init(void **parser);
int StarRec_PAL_ThreadCreate(void *thread, void *(*fn)(void *), void *arg);
int GcfGdmData_Create(struct GdmData **d) __asm__("FUN_0804dd7c");
int GcfGdmData_StartThread(struct GdmData *d, const char *name) __asm__("FUN_0804e70c");
int GcfGdmData_SetName(struct GdmData *d, void *name) __asm__("FUN_0804ef50");
int GcfGdmData_SetEntries(struct GdmData *d, void *v) __asm__("FUN_0804e030");
int GcfGdmData_SetStates(struct GdmData *d, void *v) __asm__("FUN_0804e0d4");
int GcfGdmData_SetQueue(struct GdmData *d, void *v) __asm__("FUN_0804e5c4");
int GcfGdmData_SetReplyQueue(struct GdmData *d, void *v) __asm__("FUN_0804e668");
int GcfGdmData_SetParser(struct GdmData *d, void *v) __asm__("FUN_0804e8f4");
int GcfGdmData_SetF52(struct GdmData *d, void *v) __asm__("FUN_0804e9a4");
int GcfGdmData_GetThread(struct GdmData *d, void **out) __asm__("FUN_0804e76c");
int GcfGdmData_SetState(struct GdmData *d, int v) __asm__("FUN_0804e120");
void *GcfGdm_ChanThread(void *arg) __asm__("FUN_0804ce84");
int GcfGdm_ChanCall() __asm__("FUN_0804b7b0");
int GcfGdm_ChanRecv() __asm__("FUN_0804b840");
int GcfGdm_ChanSend() __asm__("FUN_0804bac8");
int GcfGdm_ChanTimer() __asm__("FUN_0804ba84");

extern char gdm_entries[] __asm__("d_0817f4dc");
extern char gdm_states[] __asm__("d_0817f52c");
extern const char str_channelThread[] __asm__("s_0811bda8");

int GcfGdm_ChanCreate(struct GdmChanOps **out, void *name) __asm__("FUN_0804c0f4");

int GcfGdm_ChanCreate(struct GdmChanOps **out, void *name)
{
    struct GdmData *d = 0;
    void *parser = 0;
    void *parser2 = 0;
    void *queue = 0;
    void *reply = 0;
    void *thread = 0;
    struct GdmChanOps *c;

    if (out == 0)
        return 1;
    *out = internStarRec_PAL_calloc(1, 20);
    if (*out == 0)
        return 3;
    GcfGdmData_Create(&d);
    GcfGdmData_StartThread(d, str_channelThread);
    GcfGdmData_SetName(d, name);
    GcfGdmData_SetEntries(d, gdm_entries);
    GcfGdmData_SetStates(d, gdm_states);
    (*out)->ctx = d;
    if (MsgQueue_Init(&queue, 50) != 0)
        return 4;
    GcfGdmData_SetQueue(d, queue);
    if (MsgQueue_Init(&reply, 50) != 0)
        return 4;
    GcfGdmData_SetReplyQueue(d, reply);
    if (GCFParse_Init(&parser) != 0)
        return 4;
    GcfGdmData_SetParser(d, parser);
    if (GCFParse_Init(&parser2) != 0)
        return 4;
    GcfGdmData_SetF52(d, parser2);
    GcfGdmData_GetThread(d, &thread);
    if (StarRec_PAL_ThreadCreate(thread, GcfGdm_ChanThread, *out) != 0)
        return 4;
    c = *out;
    c->call = GcfGdm_ChanCall;
    c->recv = GcfGdm_ChanRecv;
    c->send = GcfGdm_ChanSend;
    c->timer = GcfGdm_ChanTimer;
    GcfGdmData_SetState(d, 0);
    return 0;
}
