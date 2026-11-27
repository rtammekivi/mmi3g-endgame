/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct PscPbStorage {
    unsigned int storage;
    unsigned int used;
    unsigned int total;
};

union PscParam {
    unsigned int type;
    unsigned short mask;
    struct PscPbStorage pbs;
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
    char pad18[0x58 - 0x18];
    union PscParam param;
    char pad64[0x39c - 0x64];
    struct PscAtJob job;
    char pad3a8[0x540 - 0x3a8];
    struct PscAtJob simJob;
};

int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int Psc_StorageFromName(const char *name, unsigned int *storage) __asm__("FUN_081807f8");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");

void Psc_UrcCpbs(struct Psc *d, char **p, int *status) __asm__("FUN_08184eac");

void Psc_UrcCpbs(struct Psc *d, char **p, int *status)
{
    struct GPhoneReq *req = &d->req;
    union PscParam *r = &d->param;
    char name[10];
    unsigned int st;

    if (GPhoneParse_Char(p, status, '(') != 0) {
        if (d->job.state == 3 && req->code == 43) {
            r->mask = 0;
            while (**p == '"' && *status == 1) {
                GPhoneParse_QuotedString(p, status, name, sizeof name, ',');
                if (Psc_StorageFromName(name, &st) == 0)
                    r->mask |= 1 << st;
            }
        } else
            *status = 2;
    } else if (d->simJob.state != 3) {
        if (d->job.state != 3 || req->code != 42)
            *status = 2;
        else {
            GPhoneParse_QuotedString(p, status, name, sizeof name, ',');
            if (Psc_StorageFromName(name, &r->pbs.storage) != 0)
                *status = 2;
            GPhoneParse_UInt(p, status, &r->pbs.used, ',');
            GPhoneParse_UInt(p, status, &r->pbs.total, 0);
            if (*status != 1)
                r->type = 12;
        }
    }
}
