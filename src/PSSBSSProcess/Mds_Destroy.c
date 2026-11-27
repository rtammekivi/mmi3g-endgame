/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mds {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int sms : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    int len;
    int fc;
    struct GPhoneReq req;
    char pad1c[0x9c - 0x1c];
    struct GPhoneReq req2;
    char pada8[0x124 - 0xa8];
    struct GPhoneReq req3;
    char pad130[0x1b4 - 0x130];
    unsigned char flags[0x208 - 0x1b4];
    char tl[0x3b4 - 0x208];
    char job3b4[0x3d8 - 0x3b4];
    char job3d8[0x45c - 0x3d8];
    char job45c[0x4e8 - 0x45c];
    char tl2[0x568 - 0x4e8];
    char job568[0x5e0 - 0x568];
    char f5e0[0x658 - 0x5e0];
    char ind[0x77c - 0x658];
    char f77c[0x7c8 - 0x77c];
    char f7c8[0x924 - 0x7c8];
    char f924[0xa80 - 0x924];
    char cops[0xabc - 0xa80];
    char at[0xaf8 - 0xabc];
    char reg[0xb30 - 0xaf8];
    char csq[0xb68 - 0xb30];
    char info[0xbb8 - 0xb68];
    char pb[0xd1c - 0xbb8];
    char fd1c[0xfe8 - 0xd1c];
    char seq[0x1020 - 0xfe8];
    char f1020[0x1058 - 0x1020];
    char f1058[0x1090 - 0x1058];
    char f1090[0x10b8 - 0x1090];
    char f10b8[0x1110 - 0x10b8];
};

extern char mds_state[] __asm__("d_083b7075+0xdc7");
extern char s_fmt[] __asm__("s_083571fc");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a6b18(void *p) __asm__("FUN_081a6b18");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int FUN_081a375c(void *p) __asm__("FUN_081a375c");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Mds_StateStr(struct Mds *h)
{
    char *p = mds_state + 7;

    StarRec_PAL_sprintf(mds_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->sms ? 'S' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return mds_state;
}

int Mds_Destroy(struct Mds *h) __asm__("FUN_0817c7bc");

int Mds_Destroy(struct Mds *h)
{
    int ret = 0;

    Mds_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        if (h->req2.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req2, 1, 0);
        if (h->req3.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req3, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f1090);
        FUN_081a5860(h->f1020);
        FUN_081a5860(h->seq);
        FUN_081a5860(h->f1058);
        FUN_081a39b4(h->pb);
        FUN_081a6b18(h->fd1c);
        FUN_081a59ac(h->info);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->reg);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a2858(h->f924);
        FUN_081a2510(h->f7c8);
        FUN_081a23b4(h->f77c);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f5e0);
        FUN_081a6754(h->f10b8);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job3d8);
        GPhoneJob_DeInit(h->job3b4);
        GPhoneJob_DeInit(h->job45c);
        GPhoneTask_DeInit(h->tl);
        GPhoneJob_DeInit(h->job568);
        GPhoneTask_DeInit(h->tl2);
    }
    return ret;
}
