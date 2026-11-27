/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct MotHfp15 {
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
    char job2[0x33c - 0x2d0];
    char job3[0x3a0 - 0x33c];
    char f3a0[0x3d8 - 0x3a0];
    char f3d8[0x450 - 0x3d8];
    char ind[0x574 - 0x450];
    char ring[0x5c0 - 0x574];
    char f5c0[0x71c - 0x5c0];
    char f71c[0x878 - 0x71c];
    char f878[0x898 - 0x878];
    char cops[0x8d4 - 0x898];
    char at[0x910 - 0x8d4];
    char f910[0x948 - 0x910];
    char csq[0x980 - 0x948];
    char slc[0x9e4 - 0x980];
    char info[0xa34 - 0x9e4];
    char pb[0xb98 - 0xa34];
    char fb98[0xbd0 - 0xb98];
    char fbd0[0xbf8 - 0xbd0];
    char fbf8[4];
};

extern char mothfp15_state[] __asm__("d_083b7075+0xe53");
extern char s_fmt[] __asm__("s_083592d4");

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
int FUN_081a6090(void *p) __asm__("FUN_081a6090");
int FUN_081a68b8(void *p) __asm__("FUN_081a68b8");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *MotHfp15_StateStr(struct MotHfp15 *h)
{
    char *p = mothfp15_state + 7;

    StarRec_PAL_sprintf(mothfp15_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return mothfp15_state;
}

int MotHfp15_Destroy(struct MotHfp15 *h) __asm__("FUN_08195eec");

int MotHfp15_Destroy(struct MotHfp15 *h)
{
    int ret = 0;

    MotHfp15_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->fbd0);
        FUN_081a5860(h->fb98);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->f910);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a2858(h->f71c);
        FUN_081a2510(h->f5c0);
        FUN_081a23b4(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f3d8);
        FUN_081a6090(h->f878);
        FUN_081a68b8(h->f3a0);
        FUN_081a6754(h->fbf8);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job3);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
