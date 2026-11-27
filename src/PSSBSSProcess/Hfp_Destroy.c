/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Hfp {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int init : 1;
    unsigned int more : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[4];
    char task[0x244 - 0x98];
    char job[0x2cc - 0x244];
    char job2[0x308 - 0x2cc];
    char f308[0x380 - 0x308];
    char ind[0x4a4 - 0x380];
    char clip[0x600 - 0x4a4];
    char cops[0x63c - 0x600];
    char slc[0x6a0 - 0x63c];
    char info[0x6f0 - 0x6a0];
    char pb[0x854 - 0x6f0];
    char f854[0x88c - 0x854];
    char f88c[0x8b4 - 0x88c];
    char f8b4[0x8c0 - 0x8b4];
};

extern char hfp_state[] __asm__("d_083b7075+0xd7b");
extern char s_fmt[] __asm__("s_083560a8");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int GPhoneSlc_DeInit(void *s) __asm__("FUN_08167e48");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Hfp_StateStr(struct Hfp *h)
{
    char *p = hfp_state + 9;

    StarRec_PAL_sprintf(hfp_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->init ? 'I' : '-';
    *p++ = h->more ? 'M' : '-';
    *p++ = ' ';
    *p = 0;
    return hfp_state;
}

int Hfp_Destroy(struct Hfp *h) __asm__("FUN_08171020");

int Hfp_Destroy(struct Hfp *h)
{
    int ret = 0;

    Hfp_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f88c);
        FUN_081a5860(h->f854);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a2bec(h->cops);
        FUN_081a2510(h->clip);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f308);
        FUN_081a6754(h->f8b4);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
