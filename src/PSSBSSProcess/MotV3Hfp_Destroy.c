/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct MotV3Hfp {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int f0b2 : 1;
    unsigned int f0b3 : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[0x9c - 0x94];
    char task[0x248 - 0x9c];
    char job[0x2d8 - 0x248];
    char job2[0x308 - 0x2d8];
    char f308[0x380 - 0x308];
    char ind[0x4a4 - 0x380];
    char ring[0x600 - 0x4a4];
    char cops[0x63c - 0x600];
    char pin[0x6b8 - 0x63c];
    char reg[0x6f0 - 0x6b8];
    char at[0x72c - 0x6f0];
    char slc[0x790 - 0x72c];
    char info[0x7e0 - 0x790];
    char pb[0x944 - 0x7e0];
    char f944[0x97c - 0x944];
    char f97c[0x9a4 - 0x97c];
    char f9a4[4];
};

extern char motv3_state[] __asm__("d_083b7075+0xe2b");
extern char s_fmt[] __asm__("s_08358a84");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int GPhoneSlc_DeInit(void *s) __asm__("FUN_08167e48");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a301c(void *p) __asm__("FUN_081a301c");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *MotV3Hfp_StateStr(struct MotV3Hfp *h)
{
    char *p = motv3_state + 9;

    StarRec_PAL_sprintf(motv3_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = h->f0b2 ? 'I' : '-';
    *p++ = h->f0b3 ? 'M' : '-';
    *p++ = ' ';
    *p = 0;
    return motv3_state;
}

int MotV3Hfp_Destroy(struct MotV3Hfp *h) __asm__("FUN_081901b0");

int MotV3Hfp_Destroy(struct MotV3Hfp *h)
{
    int ret = 0;

    MotV3Hfp_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f97c);
        FUN_081a5860(h->f944);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a3494(h->reg);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a301c(h->pin);
        FUN_081a2bec(h->cops);
        FUN_081a2510(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f308);
        FUN_081a6754(h->f9a4);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
