/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct AC75Chan {
    struct GPhoneReq req;
    char pad0c[0x2c - 0xc];
    struct GPhoneReq req2;
    char pad38[76 - 0x38];
};

struct AC75 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int sms : 1;
    unsigned int : 29;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    char pad1c[0x28 - 0x1c];
    struct AC75Chan chan[4];
    char pad158[0x1c0 - 0x158];
    struct GPhoneReq req1c0;
    char pad1cc[0x250 - 0x1cc];
    unsigned char flags[4];
    unsigned int f0 : 8;
    unsigned int f1 : 2;
    unsigned int f2 : 1;
    unsigned int f3 : 5;
    unsigned int : 16;
    int f258;
    int f25c;
    char pad260[0x284 - 0x260];
    char task284[0x2a0 - 0x284];
    char task2a0[0x5dc - 0x2a0];
    char job5dc[0x5fc - 0x5dc];
    char job5fc[0x624 - 0x5fc];
    char job624[0x648 - 0x624];
    char job648[0x66c - 0x648];
    char job66c[0xaf8 - 0x66c];
    char taskaf8[0xb78 - 0xaf8];
    char jobb78[0xb9c - 0xb78];
    char jobb9c[0xbbc - 0xb9c];
    char jobbbc[0xc30 - 0xbbc];
    char jobc30[0xc6c - 0xc30];
    char jobc6c[0xcc0 - 0xc6c];
    char jobcc0[0xce0 - 0xcc0];
    char jobce0[0xd20 - 0xce0];
    char fd20[0xd98 - 0xd20];
    char ind[0xebc - 0xd98];
    char febc[0xf08 - 0xebc];
    char ff08[0x1064 - 0xf08];
    char at1064[0x10a0 - 0x1064];
    char f10a0[0x111c - 0x10a0];
    char f111c[0x1154 - 0x111c];
    char f1154[0x118c - 0x1154];
    char f118c[0x12f0 - 0x118c];
    char f12f0[0x1318 - 0x12f0];
    char f1318[0x1324 - 0x1318];
    char f1324[0x1370 - 0x1324];
    char f1370[0x1678 - 0x1370];
    char job1678[0x18c0 - 0x1678];
    char job18c0[0x1b08 - 0x18c0];
    char at1b08[0x1b44 - 0x1b08];
    char at1b44[4];
};

extern char ac75_dbg[] __asm__("d_083b7075+3431");
extern char s_06X[] __asm__("s_08355d40");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a629c(void *p) __asm__("FUN_081a629c");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a6b18(void *p) __asm__("FUN_081a6b18");
int FUN_081a375c(void *p) __asm__("FUN_081a375c");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a301c(void *p) __asm__("FUN_081a301c");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
unsigned char GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_Deinit(void *l) __asm__("FUN_08163410");

int AC75_Destroy(struct AC75 *d) __asm__("FUN_0816e8ec");

static __inline__ void AC75_DumpState(struct AC75 *d)
{
    char *p = ac75_dbg + 7;
    int i;

    StarRec_PAL_sprintf(ac75_dbg, s_06X, d);
    *p++ = d->open ? 'I' : '-';
    *p++ = ' ';
    for (i = 0; i < 4; i++)
        *p++ = d->chan[i].req.id ? 'p' : '-';
    *p++ = d->wait ? 'W' : '-';
    *p++ = d->sms ? 'S' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
}

int AC75_Destroy(struct AC75 *d)
{
    int ret = 0;

    AC75_DumpState(d);
    if (!d->open)
        ret = -100;
    else {
        if (d->f0 || d->f1 || d->f2 || d->f3) {
            d->f0 = 0;
            d->f1 = 0;
            d->f2 = 0;
            d->f3 = 0;
            AC75_SendParam(d, 16);
        }
        if (d->f258) {
            d->f258 = 0;
            AC75_SendParam(d, 22);
        }
        if (d->f25c) {
            d->f25c = 0;
            AC75_SendParam(d, 19);
        }
        if (d->chan[0].req.id)
            GPhoneSrv_Dispatch(d->srv, &d->chan[0].req, 1, 0);
        if (d->chan[3].req2.id)
            GPhoneSrv_Dispatch(d->srv, &d->chan[3].req2, 1, 0);
        if (d->req1c0.id)
            GPhoneSrv_Dispatch(d->srv, &d->req1c0, 1, 0);
        d->open = 0;
        FUN_081a629c(d->f1324);
        FUN_081a5694(d->f12f0);
        FUN_081a39b4(d->f118c);
        FUN_081a6b18(d->f1370);
        FUN_081a375c(d->f1154);
        FUN_081a3494(d->f111c);
        FUN_081a301c(d->f10a0);
        GPhoneAtReq_DeInit(d->at1064);
        FUN_081a2510(d->ff08);
        FUN_081a23b4(d->febc);
        GPhoneInd_DeInit(d->ind);
        FUN_081a1c9c(d->fd20);
        GPhoneAtReq_DeInit(d->at1b44);
        FUN_081a6754(d->f1318);
        GPhoneFlags_DeInit(d->flags);
        GPhoneJob_DeInit(d->job5fc);
        GPhoneJob_DeInit(d->job5dc);
        GPhoneJob_DeInit(d->job624);
        GPhoneJob_DeInit(d->job648);
        GPhoneJob_DeInit(d->job66c);
        GPhoneJob_DeInit(d->jobc30);
        GPhoneJob_DeInit(d->jobbbc);
        GPhoneJob_DeInit(d->jobb9c);
        GPhoneJob_DeInit(d->job18c0);
        GPhoneJob_DeInit(d->job1678);
        GPhoneJob_DeInit(d->jobc6c);
        GPhoneJob_DeInit(d->jobce0);
        GPhoneJob_DeInit(d->jobcc0);
        GPhoneAtReq_DeInit(d->at1b08);
        GPhoneTask_Deinit(d->task2a0);
        GPhoneTask_Deinit(d->task284);
        GPhoneJob_DeInit(d->jobb78);
        GPhoneTask_Deinit(d->taskaf8);
    }
    return ret;
}
