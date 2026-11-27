/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Hfp10Clcc {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[0xa0 - 0x94];
    char task[0x24c - 0xa0];
    char job[0x2d0 - 0x24c];
    char job2[0x324 - 0x2d0];
    char job3[0x370 - 0x324];
    char job4[0x3b4 - 0x370];
    char cbc[0x3ec - 0x3b4];
    char f3ec[0x464 - 0x3ec];
    char ind[0x588 - 0x464];
    char ring[0x5d4 - 0x588];
    char clip[0x730 - 0x5d4];
    char ccwa[0x88c - 0x730];
    char cops[0x8c8 - 0x88c];
    char at[0x904 - 0x8c8];
    char reg[0x93c - 0x904];
    char csq[0x974 - 0x93c];
    char slc[0x9d8 - 0x974];
    char info[0xa28 - 0x9d8];
    char pb[0xb8c - 0xa28];
    char fb8c[0xbc4 - 0xb8c];
    char dtmf[0xbec - 0xbc4];
    char fbec[4];
};

extern char hfp10clcc_state[] __asm__("d_083b7075+0xe67");
extern char s_fmt[] __asm__("s_08359718");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int GPhoneSlc_DeInit(void *s) __asm__("FUN_08167e48");
int FUN_081a375c(void *p) __asm__("FUN_081a375c");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a68b8(void *p) __asm__("FUN_081a68b8");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Hfp10Clcc_StateStr(struct Hfp10Clcc *h)
{
    char *p = hfp10clcc_state + 7;

    StarRec_PAL_sprintf(hfp10clcc_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return hfp10clcc_state;
}

int Hfp10Clcc_Destroy(struct Hfp10Clcc *h) __asm__("FUN_081991c0");

int Hfp10Clcc_Destroy(struct Hfp10Clcc *h)
{
    int ret = 0;

    Hfp10Clcc_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->dtmf);
        FUN_081a5860(h->fb8c);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->reg);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a2858(h->ccwa);
        FUN_081a2510(h->clip);
        FUN_081a23b4(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f3ec);
        FUN_081a68b8(h->cbc);
        FUN_081a6754(h->fbec);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job3);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job4);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
