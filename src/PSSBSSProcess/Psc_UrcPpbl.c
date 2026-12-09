/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscJob {
    void *list;
};

struct PscSlot {
    int id;
    int code;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    struct PscSlot slot;
    char pad9c[0x1cc - 0x9c];
    char tasks[0x410 - 0x1cc];
    struct PscJob job;
    char pad414[0x488 - 0x414];
    int f488;
};

struct PscPpbl {
    int index;
    char name[0xa1];
    char number[41];
    int f0d0;
    int type;
    int f0d8;
};

extern const char empty[] __asm__("d_08357c2a+2");
extern const char s_08357c68[] __asm__("s_08357c68");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int PscJob_GetCb(struct PscJob *job, int *cb) __asm__("FUN_081a19a8");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneTask_Trigger(void *l, struct PscJob *job) __asm__("FUN_08163862");
int FUN_08046bc4(const char *src, int len, char *dst, int max) __asm__("FUN_08046bc4");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void *data, int len) __asm__("FUN_0815b2d0");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int GPhoneTask_Add(void *l, struct PscJob *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_UrcPpbl(struct Psc *d, char **p, int *status) __asm__("FUN_081855d4");

void Psc_UrcPpbl(struct Psc *d, char **p, int *status)
{
    struct PscPpbl e;
    char cs[10];
    char raw[0xa1];
    int cb;
    struct PscPpbl *pe;
    struct PscSlot *slot = &d->slot;
    char *pcs;
    char *praw;
    int ret;

    pcs = cs;
    cs[0] = empty[0];
    memset(pcs + 1, 0, sizeof cs - 1);
    praw = raw;
    praw[0] = empty[0];
    memset(praw + 1, 0, sizeof raw - 1);
    ret = GPhoneParse_Char(p, status, '(');
    if (ret != 0 || slot->code != 85 || slot->id == 0)
        return;
    if (**p == '"') {
        PscJob_GetCb(&d->job, &cb);
        if (cb != 0) {
            GPhoneParse_QuotedString(p, status, pcs, sizeof cs, 0);
            if (StarRec_PAL_strcmp(s_08357c68, pcs) == 0)
                d->f488 = 1;
            GPhoneTask_Trigger(d->tasks, &d->job);
        }
    } else {
        GPhoneParse_UInt(p, status, &e.index, ',');
        GPhoneParse_QuotedString(p, status, e.number, sizeof e.number, ',');
        GPhoneParse_QuotedString(p, status, praw, sizeof raw, ',');
        if (FUN_08046bc4(praw, -1, e.name, sizeof e.name) != 0)
            *status = 2;
        GPhoneParse_UInt(p, status, &e.type, 0);
        e.f0d0 = 0;
        if (*status != 1)
            StarRec_PAL_memset(&e, 0, sizeof e);
        pe = &e;
        GPhoneSrv_SendData(d->srv, 11, &pe, sizeof e);
        GPhoneTask_Remove(d->tasks, &d->job, 0);
        d->job.list = 0;
        GPhoneTask_Add(d->tasks, &d->job, 10, 15000, 1000);
    }
}
