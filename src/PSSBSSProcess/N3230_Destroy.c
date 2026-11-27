/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct N3230 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[4];
    char task[0x244 - 0x98];
    char job[0x2d8 - 0x244];
    char job2[0x318 - 0x2d8];
    char f318[0x390 - 0x318];
    char ind[0x4b4 - 0x390];
    char clcc[0x500 - 0x4b4];
    char clip[0x65c - 0x500];
    char f65c[0x7b8 - 0x65c];
    char f7b8[0x7f4 - 0x7b8];
    char cpas[0x830 - 0x7f4];
    char creg[0x868 - 0x830];
    char f868[0x8a0 - 0x868];
    char slc[0x904 - 0x8a0];
    char info[0x954 - 0x904];
    char pb[0xab8 - 0x954];
    char fab8[0xaf0 - 0xab8];
    char faf0[0xb18 - 0xaf0];
    char fb18[0xb24 - 0xb18];
};

extern char n3230_state[] __asm__("d_083b7075+0xd9f");
extern char s_fmt[] __asm__("s_08356848");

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
int GPhoneAtReq_DeInit(void *p) __asm__("FUN_08167c00");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *N3230_StateStr(struct N3230 *h)
{
    char *p = n3230_state + 7;

    StarRec_PAL_sprintf(n3230_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return n3230_state;
}

int N3230_Destroy(struct N3230 *h) __asm__("FUN_08175f9c");

int N3230_Destroy(struct N3230 *h)
{
    int ret = 0;

    N3230_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->faf0);
        FUN_081a5860(h->fab8);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->f868);
        FUN_081a3494(h->creg);
        FUN_081a2bec(h->f7b8);
        GPhoneAtReq_DeInit(h->cpas);
        FUN_081a2858(h->f65c);
        FUN_081a2510(h->clip);
        FUN_081a23b4(h->clcc);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f318);
        FUN_081a6754(h->fb18);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
