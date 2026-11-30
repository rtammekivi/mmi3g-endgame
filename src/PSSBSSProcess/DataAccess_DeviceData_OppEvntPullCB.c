/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD_Opp {
    int state;
    int busy;
    int pending;
    char pad0c[0x20 - 0x0c];
    char name[0xa4 - 0x20];
    int type;
    char pada8[0xb0 - 0xa8];
    int done;
    char entry[0x4188 - 0xb4];
    int count;
};

struct DeviceData {
    void *owner;
    char pad004[0x54 - 0x004];
    int codec;
    char pad058[0xbc - 0x058];
    int oppOpen;
    char padc0[0xc8 - 0xc0];
    int phase;
    char padcc[0xdc - 0xcc];
    int oppState;
    char pade0[0xe8 - 0xe0];
    int rxCount;
    int rxSize;
    char padf0[0x128 - 0xf0];
    const char *readName;
};

struct DD_OppEvnt {
    struct DeviceData *m;
    struct DD_Opp *opp;
    const char *name;
};

extern const char msg_noName[] __asm__("s_0826e0e0");
extern const char msg_noOpp[] __asm__("s_0826e128");
extern const char msg_noObjName[] __asm__("s_0826e170");
extern const char msg_notOpen[] __asm__("s_0826e1b8");
extern const char ev_pullStart[] __asm__("s_0826e1f4");
extern const char msg_readFailed[] __asm__("s_0826e20c");
extern const char ev_pullComplete[] __asm__("s_0826e268");
extern const char msg_entryFailed[] __asm__("s_0826e284");
extern const char msg_aborted[] __asm__("s_0826e2e8");
extern const char msg_discarded[] __asm__("s_0826e34c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_BssServiceRead_SendCall(struct DeviceData *da, int codec, const char *pSysCallName) __asm__("FUN_080bad5c");
int DataAccess_DeviceData_VCEntryEvent(struct DeviceData *m, int id, int a, int b, int status, int c, void *entry)
    __asm__("FUN_08068744");

void DataAccess_DeviceData_OppEvntPullCB(struct DD_OppEvnt *ctx, int status) __asm__("FUN_08069c78");

void DataAccess_DeviceData_OppEvntPullCB(struct DD_OppEvnt *ctx, int status)
{
    int r;
    int r2;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (ctx->name == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_noName);
        else if (ctx->opp == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_noOpp);
        else if (ctx->opp->name == 0)
            CDispatcher_SendError2Router(ctx->m->owner, msg_noObjName);
        else if (ctx->m->oppOpen != 1 || ctx->m->oppState != 3)
            CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
        else if (status == 1) {
            if ((r = StarRec_PAL_strcmp(ev_pullStart, ctx->name)) == 0) {
                ctx->opp->state = status;
                ctx->m->rxCount = r;
                ctx->m->rxSize = r;
                ctx->opp->count = r;
                if (ctx->opp->done == 1 && ctx->opp->pending == 0 && ctx->opp->busy == 0) {
                    if (DataAccess_BssServiceRead_SendCall(ctx->m, ctx->m->codec, ctx->m->readName) != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_readFailed);
                    else
                        ctx->opp->busy = status;
                }
                ctx->m->phase = 12;
            } else if ((r2 = StarRec_PAL_strcmp(ev_pullComplete, ctx->name)) == 0) {
                if (ctx->opp->state == 1) {
                    ctx->opp->state = r2;
                    if (ctx->opp->type == 0)
                        r = DataAccess_DeviceData_VCEntryEvent(ctx->m, -1, 2, 38, status, r2, ctx->opp->entry);
                    else if (ctx->opp->type == 1)
                        r = DataAccess_DeviceData_VCEntryEvent(ctx->m, -1, 0, 39, status, r2, ctx->opp->entry);
                    else
                        r = DataAccess_DeviceData_VCEntryEvent(ctx->m, -1, 0, 40, status, r2, ctx->opp->entry);
                    if (r != 0)
                        CDispatcher_SendError2Router(ctx->m->owner, msg_entryFailed);
                    ctx->m->phase = 11;
                }
            }
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    internStarRec_PAL_free(ctx);
}
