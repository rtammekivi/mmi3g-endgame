/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_sub2b4 {
    int a;
    int b;
};

struct DA_irmc {
    int f[5];
};

struct DA_fbus {
    int f[4];
};

struct DA_opp {
    int f[0x2d];
};

struct DA_sync {
    char pad00[0x34];
    void *thr;
    char pad38[0x50 - 0x38];
    int f50;
    int f54;
};

struct PBAP_PullParam {
    int btHandle;
    const char *pObjectName;
    int maxCount;
    int vcOffset;
    const char *vcFilter;
    int vcFormat;
};

struct DA_pbap {
    int open;
    int pending;
    int aborted;
    int ready;
    struct PBAP_PullParam pull;
    int flow;
};

struct DataAccess {
    void *owner;
    char pad004[0x020 - 0x004];
    void *sema;
    char pad024[0x060 - 0x024];
    int f60;
    char pad064[0x0bc - 0x064];
    int opened;
    int protocol;
    int status;
    int mode;
    char padcc[0x0d8 - 0x0cc];
    int btHandle;
    char paddc[0x0e4 - 0x0dc];
    char *bufe4;
    char pade8[0x0f0 - 0x0e8];
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    char *buf108;
    char *buf10c;
    char *buf110;
    char *buf114;
    char *buf118;
    char *buf11c;
    char *buf120;
    char *buf124;
    char *buf128;
    char *buf12c;
    char *buf130;
    char *buf134;
    char *buf138;
    char *buf13c;
    char *buf140;
    char pad144[0x148 - 0x144];
    struct DA_irmc *buf148;
    struct DA_fbus *buf14c;
    struct DA_fbus *buf150;
    struct DA_opp *buf154;
    struct DA_pbap *buf158;
    struct DA_sync *buf15c;
    char pad160[0x188 - 0x160];
    int invalid;
    char pad18c[0x2b4 - 0x18c];
    struct DA_sub2b4 *buf2b4;
    int prio;
};

struct DA_openCtx {
    struct DataAccess *m;
    void *req;
    char name[32];
    int handle;
    long type;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");
int sDataAccess_Build_SyscallName(struct DataAccess *m, const char *inst, const char *func, char **out) __asm__("FUN_080ba504");
int sDataAccess_ProtocolOpen(struct DataAccess *m, int type) __asm__("FUN_08062a94");
int DataAccess_PDIParser_Init(struct DataAccess *m, void *callback, unsigned int encoding, unsigned int charset) __asm__("FUN_08069e48");
int DataAccess_VCardParserInit(struct DataAccess *da, void *p) __asm__("FUN_08063740");
int dsdk_Create(void **pp, void *cb, void *arg, int prio) __asm__("FUN_0809050c");
int DA_PDIParser_PropertyCallback(void) __asm__("FUN_0806a090");
int DataAccess_DataSync_EventCB(void) __asm__("FUN_080b85a4");

extern const char s_OK[] __asm__("s_082d5e94");
extern const char s_NOT_ALLOWED[] __asm__("s_082d5ea4");
extern const char s_SYSTEM_ERROR[] __asm__("s_082d5ebc");
extern const char s_ABORTED[] __asm__("s_082d5fc0");
extern const char key_result[] __asm__("s_082d5fd4");
extern const char name_pb[] __asm__("s_082d67f4");
extern const char filter_sim[] __asm__("s_082d68b0");
extern const char msg_callocContainer[] __asm__("s_082d95a4");
extern const char msg_callocFailed[] __asm__("s_082d95e0");
extern const char suf_Write[] __asm__("s_082d9628");
extern const char msg_buildFailed[] __asm__("s_082d9630");
extern const char suf_Read[] __asm__("s_082d9680");
extern const char suf_ReadAbort[] __asm__("s_082d9688");
extern const char msg_mallocFbus[] __asm__("s_082d9694");
extern const char msg_mallocFbusL2c[] __asm__("s_082d96d8");
extern const char msg_protocolOpen[] __asm__("s_082d9720");
extern const char suf_Pull[] __asm__("s_082d976c");
extern const char msg_buildPull[] __asm__("s_082d9774");
extern const char msg_buildRead[] __asm__("s_082d97c8");
extern const char suf_Abort[] __asm__("s_082d981c");
extern const char msg_buildAbort[] __asm__("s_082d9824");
extern const char msg_mallocIrmc[] __asm__("s_082d987c");
extern const char msg_pdiInit[] __asm__("s_082d98c0");
extern const char suf_Push[] __asm__("s_082d9908");
extern const char msg_mallocOpp[] __asm__("s_082d9910");
extern const char msg_vcardInit[] __asm__("s_082d9954");
extern const char suf_PullPhoneBook[] __asm__("s_082d9998");
extern const char msg_buildPbPull[] __asm__("s_082d99a8");
extern const char suf_GetCount[] __asm__("s_082d9a0c");
extern const char msg_buildPbCount[] __asm__("s_082d9a18");
extern const char msg_buildPbRead[] __asm__("s_082d9a78");
extern const char msg_buildPbAbort[] __asm__("s_082d9ad4");
extern const char msg_mallocPbap[] __asm__("s_082d9b30");
extern const char msg_mallocSync[] __asm__("s_082d9b74");
extern const char msg_syncInit[] __asm__("s_082d9bb8");
extern const char msg_unknown[] __asm__("s_082d9bf0");
extern const char msg_version[] __asm__("s_082d9c20");
extern const char msg_respFailed[] __asm__("s_082d9c68");
extern const char msg_aborted[] __asm__("s_082d9cb8");
extern const char msg_sendFailed[] __asm__("s_082d9cfc");
extern const char msg_discarded[] __asm__("s_082d9d48");

void DataAccess_Call_OpenCB(void *arg, int status) __asm__("FUN_080ba5f0");

void DataAccess_Call_OpenCB(void *arg, int status)
{
    const char *str = s_OK;
    void *buf = 0;
    struct DA_openCtx *ctx = arg;
    struct DA_sync *sync;
    struct DA_pbap *pbap;
    struct PBAP_PullParam *pull;
    int type;
    int t2;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (ctx->m->opened != 3 || ctx->m->protocol != 7) {
                str = s_NOT_ALLOWED;
            } else {
                ctx->m->mode = 11;
                ctx->m->invalid = 0;
                if (ctx->m->f60 == 0) {
                    if ((ctx->m->buf2b4 = internStarRec_PAL_calloc(1, 0x794)) == 0) {
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_callocContainer);
                    }
                    ctx->m->buf2b4->b = 0;
                    ctx->m->buf2b4->a = 0;
                }
                type = ctx->type;
                if (type == 1 || type == 2) {
                    buf = internStarRec_PAL_calloc(1, 0x19a0);
                    if (buf == 0) {
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_callocFailed);
                    } else {
                        ctx->m->bufe4 = buf;
                    }
                    ctx->m->ff8 = 0;
                    ctx->m->ffc = 0;
                    ctx->m->f100 = 0;
                    ctx->m->f104 = 0;
                    t2 = ctx->type;
                    if (t2 == 1) {
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Write, &ctx->m->buf114) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Read, &ctx->m->buf118) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_ReadAbort, &ctx->m->buf11c) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        ctx->m->buf14c = internStarRec_PAL_malloc(0x10);
                        if (ctx->m->buf14c == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocFbus);
                        } else {
                            StarRec_PAL_memset(ctx->m->buf14c, 0, 0x10);
                            ctx->m->buf14c->f[0] = 1;
                            ctx->m->buf14c->f[1] = 0;
                            ctx->m->buf14c->f[2] = 0;
                            ctx->m->buf14c->f[3] = 1;
                            ctx->m->ff0 = 0;
                            ctx->m->ff4 = 0;
                        }
                    } else if (t2 == 2) {
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Write, &ctx->m->buf120) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Read, &ctx->m->buf124) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if ((ctx->m->buf150 = internStarRec_PAL_malloc(0x10)) == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocFbusL2c);
                        } else {
                            StarRec_PAL_memset(ctx->m->buf150, 0, 0x10);
                            ctx->m->buf150->f[0] = 1;
                            ctx->m->buf150->f[1] = 0;
                            ctx->m->buf150->f[2] = 0;
                            ctx->m->buf150->f[3] = 1;
                            ctx->m->ff0 = 0;
                            ctx->m->ff4 = 0;
                        }
                    }
                    StarRec_PAL_SemaSignal(ctx->m->sema);
                    if (sDataAccess_ProtocolOpen(ctx->m, ctx->type) != 0) {
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_protocolOpen);
                    } else
                        ctx->m->opened = 1;
                } else {
                    if (type == 0 || type == 6) {
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Pull, &ctx->m->buf108) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildPull);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Read, &ctx->m->buf10c) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildRead);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Abort, &ctx->m->buf110) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildAbort);
                        }
                        if ((ctx->m->buf148 = internStarRec_PAL_malloc(0x14)) == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocIrmc);
                        } else {
                            StarRec_PAL_memset(ctx->m->buf148, 0, 0x14);
                            if (DataAccess_PDIParser_Init(ctx->m, DA_PDIParser_PropertyCallback, 2, 3) != 0) {
                                str = s_SYSTEM_ERROR;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_pdiInit);
                            }
                            ctx->m->buf148->f[0] = 1;
                            ctx->m->buf148->f[1] = 0;
                            ctx->m->buf148->f[2] = 0;
                            ctx->m->buf148->f[3] = 0;
                            ctx->m->buf148->f[4] = 1;
                        }
                        ctx->m->opened = 1;
                    } else if (type == 3) {
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Read, &ctx->m->buf128) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Write, &ctx->m->buf130) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Push, &ctx->m->buf12c) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildFailed);
                        }
                        ctx->m->buf154 = internStarRec_PAL_malloc(0x62d4);
                        if (ctx->m->buf154 == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocOpp);
                        } else {
                            void *vp = (char *)ctx->m->buf154 + 0xb4;
                            StarRec_PAL_memset(ctx->m->buf154, 0, 0x62d4);
                            if (DataAccess_VCardParserInit(ctx->m, vp) != 0) {
                                str = s_SYSTEM_ERROR;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_vcardInit);
                            }
                            ctx->m->buf154->f[0] = 0;
                            ctx->m->buf154->f[1] = 0;
                            ctx->m->buf154->f[2] = 0;
                            ctx->m->buf154->f[3] = 0;
                            ctx->m->buf154->f[4] = 0;
                            ctx->m->buf154->f[5] = 0;
                            ctx->m->buf154->f[6] = 0;
                            ctx->m->buf154->f[7] = 1;
                            ctx->m->buf154->f[0x28] = 0;
                            ctx->m->buf154->f[0x29] = 0;
                            ctx->m->buf154->f[0x2a] = 0;
                            ctx->m->buf154->f[0x2b] = 0;
                            ctx->m->buf154->f[0x2c] = 1;
                        }
                        ctx->m->opened = 1;
                    } else if (type == 4) {
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_PullPhoneBook, &ctx->m->buf134) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildPbPull);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_GetCount, &ctx->m->buf138) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildPbCount);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Read, &ctx->m->buf13c) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildPbRead);
                        }
                        if (sDataAccess_Build_SyscallName(ctx->m, ctx->name, suf_Abort, &ctx->m->buf140) != 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_buildPbAbort);
                        }
                        ctx->m->buf158 = internStarRec_PAL_malloc(0x2c);
                        if (ctx->m->buf158 == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocPbap);
                        } else {
                            pbap = ctx->m->buf158;
                            pull = &pbap->pull;
                            StarRec_PAL_memset(pbap, 0, 0x2c);
                            if (DataAccess_PDIParser_Init(ctx->m, DA_PDIParser_PropertyCallback, 2, 1) != 0) {
                                str = s_SYSTEM_ERROR;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_pdiInit);
                            }
                            pull->vcFormat = 1;
                            ctx->m->buf158->open = 1;
                            ctx->m->buf158->pending = 0;
                            ctx->m->buf158->aborted = 0;
                            ctx->m->buf158->ready = 0;
                            ctx->m->buf158->flow = 1;
                            pbap->pull.btHandle = ctx->m->btHandle;
                            pull->vcOffset = 0;
                            pull->pObjectName = name_pb;
                            pull->maxCount = 0xffff;
                            pull->vcFilter = filter_sim;
                        }
                        ctx->m->opened = 1;
                    } else if (type == 5) {
                        ctx->m->buf15c = internStarRec_PAL_malloc(0x58);
                        if (ctx->m->buf15c == 0) {
                            str = s_SYSTEM_ERROR;
                            CDispatcher_SendError2Router(ctx->m->owner, msg_mallocSync);
                        } else {
                            sync = ctx->m->buf15c;
                            StarRec_PAL_memset(sync, 0, 0x58);
                            if (DataAccess_PDIParser_Init(ctx->m, DA_PDIParser_PropertyCallback, 2, 3) != 0) {
                                str = s_SYSTEM_ERROR;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_pdiInit);
                            }
                            if (dsdk_Create(&sync->thr, DataAccess_DataSync_EventCB, ctx->m, ctx->m->prio) != 1) {
                                str = s_SYSTEM_ERROR;
                                CDispatcher_SendError2Router(ctx->m->owner, msg_syncInit);
                            }
                            ctx->m->buf15c->f50 = 1;
                            ctx->m->buf15c->f54 = 1;
                        }
                        ctx->m->opened = 1;
                    } else {
                        str = s_SYSTEM_ERROR;
                        CDispatcher_SendError2Router(ctx->m->owner, msg_unknown);
                    }
                }
                CDispatcher_SendInfo2Router(ctx->m->owner, msg_version);
            }
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, str) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
            if (DataAccess_SendGCFResp(ctx->m, ctx->req, key_result, s_ABORTED) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
            else
                ctx->req = 0;
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
