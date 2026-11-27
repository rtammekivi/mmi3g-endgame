/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct SieHfp {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    struct GPhoneReq req94;
    char pada0[0x11c - 0xa0];
    unsigned char flags[0x124 - 0x11c];
    char task[0x2d0 - 0x124];
    char job[0x354 - 0x2d0];
    char job2[0x3e8 - 0x354];
    char job3[0x428 - 0x3e8];
    char f428[0x4a0 - 0x428];
    char ind[0x5c4 - 0x4a0];
    char f5c4[0x610 - 0x5c4];
    char cops[0x64c - 0x610];
    char at[0x688 - 0x64c];
    char f688[0x704 - 0x688];
    char f704[0x73c - 0x704];
    char csq[0x774 - 0x73c];
    char slc[0x7d8 - 0x774];
    char info[0x828 - 0x7d8];
    char pb[0x98c - 0x828];
    char f98c[0x9c4 - 0x98c];
    char f9c4[0x9ec - 0x9c4];
    char f9ec[0x9f8 - 0x9ec];
    char f9f8[4];
};

extern char siehfp_state[] __asm__("d_083b7075+0xe03");
extern char s_fmt[] __asm__("s_08358260");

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
int FUN_081a301c(void *p) __asm__("FUN_081a301c");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *SieHfp_StateStr(struct SieHfp *h)
{
    char *p = siehfp_state + 7;

    StarRec_PAL_sprintf(siehfp_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return siehfp_state;
}

int SieHfp_Destroy(struct SieHfp *h) __asm__("FUN_0818ad40");

int SieHfp_Destroy(struct SieHfp *h)
{
    int ret = 0;

    SieHfp_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        if (h->req94.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req94, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f9c4);
        FUN_081a5860(h->f98c);
        FUN_081a39b4(h->pb);
        FUN_081a6b18(h->f9f8);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->f704);
        FUN_081a301c(h->f688);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a23b4(h->f5c4);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f428);
        FUN_081a6754(h->f9ec);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job3);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
