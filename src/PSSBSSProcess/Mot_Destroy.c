/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mot {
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
    char job2[0x318 - 0x2d8];
    char f318[0x390 - 0x318];
    char ind[0x4b4 - 0x390];
    char ring[0x500 - 0x4b4];
    char f500[0x65c - 0x500];
    char cops[0x698 - 0x65c];
    char at[0x6d4 - 0x698];
    char pin[0x750 - 0x6d4];
    char reg[0x788 - 0x750];
    char slc[0x7ec - 0x788];
    char info[0x83c - 0x7ec];
    char pb[0x9a0 - 0x83c];
    char f9a0[0x9d8 - 0x9a0];
    char f9d8[0xa00 - 0x9d8];
    char fa00[0xa0c - 0xa00];
};

extern char mot_state[] __asm__("d_083b7075+0xe3f");
extern char s_fmt[] __asm__("s_08358e5c");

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
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Mot_StateStr(struct Mot *h)
{
    char *p = mot_state + 7;

    StarRec_PAL_sprintf(mot_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
    return mot_state;
}

int Mot_Destroy(struct Mot *h) __asm__("FUN_08192a08");

int Mot_Destroy(struct Mot *h)
{
    int ret = 0;

    Mot_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        h->open = 0;
        FUN_081a5694(h->f9d8);
        FUN_081a5860(h->f9a0);
        FUN_081a39b4(h->pb);
        FUN_081a59ac(h->info);
        GPhoneSlc_DeInit(h->slc);
        FUN_081a3494(h->reg);
        FUN_081a301c(h->pin);
        FUN_081a2bec(h->cops);
        GPhoneAtReq_DeInit(h->at);
        FUN_081a2510(h->f500);
        FUN_081a23b4(h->ring);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f318);
        FUN_081a6754(h->fa00);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneTask_DeInit(h->task);
    }
    return ret;
}
