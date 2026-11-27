/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct N6310 {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int init : 1;
    unsigned int mux : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[4];
    char pad98[0x9c - 0x98];
    char task[0x248 - 0x9c];
    char job[0x2d8 - 0x248];
    char job2[0x30c - 0x2d8];
    char f30c[0x384 - 0x30c];
    char ind[0x4a8 - 0x384];
    char clip[0x604 - 0x4a8];
    char cops[0x640 - 0x604];
    char reg[0x678 - 0x640];
    char csq[0x6b0 - 0x678];
    char slc[0x714 - 0x6b0];
    char info[0x764 - 0x714];
    char pb[0x8c8 - 0x764];
    char f8c8[0x900 - 0x8c8];
    char f900[0x928 - 0x900];
    char f928[0x934 - 0x928];
};

extern char n6310_state[] __asm__("d_083b7075+0xdb3");
extern char s_fmt[] __asm__("s_08356bd0");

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
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *N6310_StateStr(struct N6310 *h)
{
    char *p = n6310_state + 9;

    StarRec_PAL_sprintf(n6310_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->init ? 'I' : '-';
    *p++ = h->mux ? 'M' : '-';
    *p++ = ' ';
    *p = 0;
    return n6310_state;
}

int N6310_Destroy(struct N6310 *h) __asm__("FUN_0817823c");

int N6310_Destroy(struct N6310 *h)
{
    int ret = 0;

    N6310_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f900);
        FUN_081a5860(h->f8c8);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->reg);
        FUN_081a2bec(h->cops);
        FUN_081a2510(h->clip);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f30c);
        FUN_081a6754(h->f928);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
