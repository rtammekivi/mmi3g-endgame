/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Hfp10 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int voice : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x9c - 0x18];
    unsigned char flags[4];
    char pada0[0xa4 - 0xa0];
    char task[0x250 - 0xa4];
    char job[0x2d4 - 0x250];
    char job1[0x328 - 0x2d4];
    char job2[0x368 - 0x328];
    char f368[0x3a0 - 0x368];
    char f3a0[0x418 - 0x3a0];
    char ind[0x53c - 0x418];
    char clip[0x698 - 0x53c];
    char f698[0x6d4 - 0x698];
    char f6d4[0x70c - 0x6d4];
    char f70c[0x744 - 0x70c];
    char slc[0x7a8 - 0x744];
    char info[0x7f8 - 0x7a8];
    char pb[0x95c - 0x7f8];
    char f95c[0x994 - 0x95c];
    char f994[0x9bc - 0x994];
    char f9bc[0x9c8 - 0x9bc];
    char f9c8[0xb24 - 0x9c8];
};

extern char hfp10_state[] __asm__("d_083b7075+0xd8f");
extern char s_fmt[] __asm__("s_083564a4");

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
int FUN_081a68b8(void *p) __asm__("FUN_081a68b8");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Hfp10_StateStr(struct Hfp10 *h)
{
    char *p = hfp10_state + 9;

    StarRec_PAL_sprintf(hfp10_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->voice ? 'V' : '-';
    *p++ = ' ';
    *p = 0;
    return hfp10_state;
}

int Hfp10_Destroy(struct Hfp10 *h) __asm__("FUN_08173ae0");

int Hfp10_Destroy(struct Hfp10 *h)
{
    int ret = 0;

    Hfp10_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f994);
        FUN_081a5860(h->f95c);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->f70c);
        FUN_081a3494(h->f6d4);
        FUN_081a2bec(h->f698);
        FUN_081a68b8(h->f368);
        FUN_081a2510(h->clip);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f3a0);
        FUN_081a6754(h->f9bc);
        GPhoneFlags_DeInit(h->flags);
        FUN_081a2858(h->f9c8);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job1);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
