/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Hfp15 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[0x9c - 0x94];
    char task[0x248 - 0x9c];
    char job[0x4d0 - 0x248];
    char job2[0x514 - 0x4d0];
    char f514[0x58c - 0x514];
    char ind[0x6b0 - 0x58c];
    char ring[0x6fc - 0x6b0];
    char cops[0x738 - 0x6fc];
    char at[0x774 - 0x738];
    char f774[0x7ac - 0x774];
    char csq[0x7e4 - 0x7ac];
    char slc[0x848 - 0x7e4];
    char info[0x898 - 0x848];
    char pb[0x9fc - 0x898];
    char f9fc[0xa34 - 0x9fc];
    char fa34[0xa5c - 0xa34];
    char fa5c[0xa68 - 0xa5c];
    char sms[4];
};

extern char sehfp_state[] __asm__("d_083b7075+0xe17");
extern char s_fmt[] __asm__("s_083586b4");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a6b18(void *p) __asm__("FUN_081a6b18");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int GPhoneSlc_DeInit(void *s) __asm__("FUN_08167e48");
int FUN_081a375c(void *p) __asm__("FUN_081a375c");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Hfp15_StateStr(struct Hfp15 *h)
{
    char *p = sehfp_state + 7;

    StarRec_PAL_sprintf(sehfp_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return sehfp_state;
}

int Hfp15_Destroy(struct Hfp15 *h) __asm__("FUN_0818da24");

int Hfp15_Destroy(struct Hfp15 *h)
{
    int ret = 0;

    Hfp15_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->fa34);
        FUN_081a5860(h->f9fc);
        FUN_081a39b4(h->pb);
        FUN_081a6b18(h->sms);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->f774);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a23b4(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f514);
        FUN_081a6754(h->fa5c);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
