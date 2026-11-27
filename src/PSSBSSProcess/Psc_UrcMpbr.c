/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PbEntry {
    unsigned int index;
    char name[0xa1];
    char number[41];
    unsigned int type;
    void *fd4;
    void *arg;
};

struct PbArray {
    void *arg;
    char pad4[0xc - 0x4];
    struct PbEntry *entries;
    unsigned int max;
};

struct GPhoneReq {
    int id;
    int code;
    struct PbArray pb;
};

union PscParam {
    unsigned int type;
    unsigned short count;
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad28[0x58 - 0x28];
    union PscParam param;
    char pad5c[0x64 - 0x5c];
    unsigned int first;
    unsigned int last;
    char pad6c[0x1cc - 0x6c];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x10c3 - 0x3a8];
    unsigned char ucs2;
};

extern const char empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int FUN_08046bc4(const char *src, int len, char *dst, int max) __asm__("FUN_08046bc4");
int FUN_080485cc(const char *src, int len, char *dst, int max) __asm__("FUN_080485cc");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneTask_Restart(void *l, void *job) __asm__("FUN_081635b0");

void Psc_UrcMpbr(struct Psc *d, char **p, int *status) __asm__("FUN_08184cd4");

void Psc_UrcMpbr(struct Psc *d, char **p, int *status)
{
    struct GPhoneReq *req = &d->req;
    struct PbArray *a = &d->req.pb;
    union PscParam *r = &d->param;
    char text[0xa1];
    struct PbEntry *e;

    text[0] = empty[0];
    memset(text + 1, 0, sizeof text - 1);
    if (GPhoneParse_Char(p, status, '(') != 0) {
        if (d->job.state == 3 && req->code == 42) {
            GPhoneParse_UInt(p, status, &d->first, '-');
            GPhoneParse_UInt(p, status, &d->last, ',');
            if (*status != 1)
                r->type = 12;
        } else
            *status = 2;
    } else if (d->job.state != 3 || req->code != 41)
        *status = 2;
    else {
        if (r->count >= a->max) {
            r->count++;
        } else {
            e = &a->entries[r->count];
            GPhoneParse_UInt(p, status, &e->index, ',');
            GPhoneParse_QuotedString(p, status, e->number, sizeof e->number, ',');
            GPhoneParse_UInt(p, status, &e->type, ',');
            GPhoneParse_QuotedString(p, status, text, sizeof text, 0);
            if (d->ucs2 & 1) {
                if (FUN_08046bc4(text, -1, e->name, sizeof e->name) != 0)
                    *status = 2;
            } else {
                if (FUN_080485cc(text, -1, e->name, sizeof e->name) != 0)
                    *status = 2;
            }
            e->fd4 = 0;
            e->arg = a->arg;
            if (*status == 1)
                r->count++;
            else
                StarRec_PAL_memset(e, 0, sizeof *e);
        }
        GPhoneTask_Restart(d->tasks, &d->job);
    }
}
