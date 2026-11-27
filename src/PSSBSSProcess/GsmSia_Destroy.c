/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GsmSia {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    int len;
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    unsigned char flags[0x9c - 0x94];
    char task[0x248 - 0x9c];
    char job[0x2d8 - 0x248];
    char job2[0x338 - 0x2d8];
    char job3[0x358 - 0x338];
    char f358[0x390 - 0x358];
    char f390[0x408 - 0x390];
    char ind[0x52c - 0x408];
    char f52c[0x578 - 0x52c];
    char clip[0x6d4 - 0x578];
    char f6d4[0x830 - 0x6d4];
    char f830[0x850 - 0x830];
    char cops[0x88c - 0x850];
    char at88c[0x8c8 - 0x88c];
    char f8c8[0x944 - 0x8c8];
    char reg[0x97c - 0x944];
    char csq[0x9b4 - 0x97c];
    char slc[0xa18 - 0x9b4];
    char info[0xa68 - 0xa18];
    char pb[0xbcc - 0xa68];
    char fbcc[0xc04 - 0xbcc];
    char fc04[0xc2c - 0xc04];
    char fc2c[0xc38 - 0xc2c];
    char atReq[0xcd0 - 0xc38];
};

extern char gsmsia_state[] __asm__("d_083b7075+0xddb");
extern char s_fmt[] __asm__("s_083576a0");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a5694(void *p) __asm__("FUN_081a5694");
int FUN_081a5860(void *p) __asm__("FUN_081a5860");
int FUN_081a39b4(void *p) __asm__("FUN_081a39b4");
int FUN_081a59ac(void *p) __asm__("FUN_081a59ac");
int GPhoneSlc_DeInit(void *s) __asm__("FUN_08167e48");
int FUN_081a375c(void *p) __asm__("FUN_081a375c");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a301c(void *p) __asm__("FUN_081a301c");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int FUN_081a2858(void *p) __asm__("FUN_081a2858");
int FUN_081a2510(void *p) __asm__("FUN_081a2510");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6090(void *p) __asm__("FUN_081a6090");
int FUN_081a68b8(void *p) __asm__("FUN_081a68b8");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *GsmSia_StateStr(struct GsmSia *h)
{
    char *p = gsmsia_state + 7;

    StarRec_PAL_sprintf(gsmsia_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return gsmsia_state;
}

int GsmSia_Destroy(struct GsmSia *h) __asm__("FUN_08180198");

int GsmSia_Destroy(struct GsmSia *h)
{
    int ret = 0;

    GsmSia_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->fc04);
        FUN_081a5860(h->fbcc);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->reg);
        FUN_081a301c(h->f8c8);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at88c);
        GPhoneAtReq_DeInit(h->atReq);
        FUN_081a2858(h->f6d4);
        FUN_081a2510(h->clip);
        FUN_081a23b4(h->f52c);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f390);
        FUN_081a6090(h->f830);
        FUN_081a68b8(h->f358);
        FUN_081a6754(h->fc2c);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job3);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
