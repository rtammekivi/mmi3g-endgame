/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Psc {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x94 - 0x18];
    struct GPhoneReq req94;
    char pada0[0x11c - 0xa0];
    unsigned char flags[0x120 - 0x11c];
    char ind[0x1b4 - 0x120];
    int f1b4;
    char pad1b8[0x1cc - 0x1b8];
    char tasks[4];
};

extern char psc_state[] __asm__("d_083b7075+0xdef");
extern char s_06X[] __asm__("s_08357d4c");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void Psc_SendParam(struct Psc *d, unsigned int type) __asm__("FUN_08180b98");
void Psc_SetParam3(struct Psc *d, int v) __asm__("FUN_08180bd0");
void Psc_SetParam9(struct Psc *d, int v) __asm__("FUN_08180c00");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneIndTab_DeInit(void *t) __asm__("FUN_081a1a70");
int GPhoneTask_Deinit(void *l) __asm__("FUN_08163410");

static __inline__ void Psc_StateStr(struct Psc *d)
{
    char *p = psc_state + 7;

    StarRec_PAL_sprintf(psc_state, s_06X, d);
    *p++ = d->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = d->req.id ? 'p' : '-';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = 0;
}

int Psc_Destroy(struct Psc *d) __asm__("FUN_08187660");

int Psc_Destroy(struct Psc *d)
{
    int ret = 0;
    int old;

    Psc_StateStr(d);
    if (!d->open) {
        ret = -100;
    } else {
        old = d->f1b4;
        d->f1b4 = 0;
        if (old)
            Psc_SendParam(d, 22);
        Psc_SetParam3(d, 0);
        Psc_SetParam9(d, 0);
        if (d->req.id)
            GPhoneSrv_Dispatch(d->srv, &d->req, 1, 0);
        if (d->req94.id)
            GPhoneSrv_Dispatch(d->srv, &d->req94, 1, 0);
        d->open = 0;
        GPhoneFlags_DeInit(d->flags);
        GPhoneIndTab_DeInit(d->ind);
        GPhoneTask_Deinit(d->tasks);
    }
    return ret;
}
