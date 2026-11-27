/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct AppleIphone {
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
    char job2[0x330 - 0x2d0];
    char job3[0x390 - 0x330];
    char f390[0x3c8 - 0x390];
    char f3c8[0x440 - 0x3c8];
    char ind[0x564 - 0x440];
    char ring[0x5b0 - 0x564];
    char f5b0[0x70c - 0x5b0];
    char f70c[0x868 - 0x70c];
    char f868[0x888 - 0x868];
    char cops[0x8c4 - 0x888];
    char at[0x900 - 0x8c4];
    char f900[0x938 - 0x900];
    char csq[0x970 - 0x938];
    char slc[0x9d4 - 0x970];
    char info[0xa24 - 0x9d4];
    char pb[0xb88 - 0xa24];
    char fb88[0xbc0 - 0xb88];
    char fbc0[0xbe8 - 0xbc0];
    char fbe8[4];
};

extern char appleiphone_state[] __asm__("d_083b7075+0xe8b");
extern char s_fmt[] __asm__("s_08359ee0");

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

static __inline__ char *AppleIphone_StateStr(struct AppleIphone *h)
{
    char *p = appleiphone_state + 7;

    StarRec_PAL_sprintf(appleiphone_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return appleiphone_state;
}

int AppleIphone_Destroy(struct AppleIphone *h) __asm__("FUN_0819ec08");

int AppleIphone_Destroy(struct AppleIphone *h)
{
    int ret = 0;

    AppleIphone_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->fbc0);
        FUN_081a5860(h->fb88);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a375c(h->csq);
        FUN_081a3494(h->f900);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a2858(h->f70c);
        FUN_081a2510(h->f5b0);
        FUN_081a23b4(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f3c8);
        FUN_081a6090(h->f868);
        FUN_081a68b8(h->f390);
        FUN_081a6754(h->fbe8);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job3);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
