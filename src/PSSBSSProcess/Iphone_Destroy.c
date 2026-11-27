/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Iphone {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int vr : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[0x9c - 0x94];
    char task[0x248 - 0x9c];
    char job[0x320 - 0x248];
    char job2[0x35c - 0x320];
    char f35c[0x3d4 - 0x35c];
    char ind[0x4f8 - 0x3d4];
    char clip[0x654 - 0x4f8];
    char cbc[0x68c - 0x654];
    char cops[0x6c8 - 0x68c];
    char reg[0x700 - 0x6c8];
    char csq[0x738 - 0x700];
    char slc[0x79c - 0x738];
    char info[0x7ec - 0x79c];
    char pb[0x950 - 0x7ec];
    char f950[0x988 - 0x950];
    char dtmf[0x9b0 - 0x988];
    char f9b0[0x9d0 - 0x9b0];
    char f9d0[0x9dc - 0x9d0];
    char ccwa[4];
};

extern char iphone_state[] __asm__("d_083b7075+0xe7b");
extern char s_fmt[] __asm__("s_08359a8c");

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
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a6090(void *p) __asm__("FUN_081a6090");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a68b8(void *p) __asm__("FUN_081a68b8");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Iphone_StateStr(struct Iphone *h)
{
    char *p = iphone_state + 9;

    StarRec_PAL_sprintf(iphone_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->vr ? 'V' : '-';
    *p++ = ' ';
    *p = 0;
    return iphone_state;
}

int Iphone_Destroy(struct Iphone *h) __asm__("FUN_0819bcc0");

int Iphone_Destroy(struct Iphone *h)
{
    int ret = 0;

    Iphone_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->dtmf);
        FUN_081a5860(h->f950);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->reg);
        FUN_081a2bec(h->cops);
        FUN_081a2510(h->clip);
        FUN_081a6090(h->f9b0);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f35c);
        FUN_081a68b8(h->cbc);
        FUN_081a6754(h->f9d0);
        GPhoneFlags_DeInit(h->flags);
        FUN_081a2858(h->ccwa);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
