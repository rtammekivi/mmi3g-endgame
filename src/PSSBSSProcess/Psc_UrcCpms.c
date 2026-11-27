/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct PscSmsCount {
    unsigned int used;
    unsigned int total;
};

union PscParam {
    unsigned int mask[3];
    struct PscSmsCount count;
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    unsigned int b0 : 1;
    unsigned int err : 1;
    unsigned int b2 : 1;
    unsigned int noJob : 1;
    unsigned int ok : 1;
    unsigned int b5 : 1;
    unsigned int countOnly : 1;
    unsigned int : 25;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    union PscParam param;
    char pad64[0x39c - 0x64];
    struct PscAtJob job;
    char pad3a8[0x1108 - 0x3a8];
    unsigned int smsMem[3];
};

int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int Psc_SmsStorageFromName(const char *name, unsigned int *storage) __asm__("FUN_08180894");

void Psc_UrcCpms(struct Psc *d, char **p, int *status) __asm__("FUN_081850f0");

void Psc_UrcCpms(struct Psc *d, char **p, int *status)
{
    union PscParam *r = &d->param;
    struct PscSmsCount *c;
    char name[10];
    unsigned int used = 0;
    unsigned int total = 0;
    unsigned int st;
    int err;
    int i;
    int j;
    int done;
    int k;
    unsigned int *mem;

    if (d->job.state != 3) {
        d->noJob = 1;
        d->smsMem[0] = 12;
        d->smsMem[1] = 12;
        d->smsMem[2] = 12;
        return;
    }
    if (**p == '"') {
        err = 0;
        c = &r->count;
        for (i = 0; i < 2; i++) {
            GPhoneParse_QuotedString(p, status, name, sizeof name, ',');
            GPhoneParse_UInt(p, status, &used, ',');
            GPhoneParse_UInt(p, status, &total, ',');
            if (*status != 1 || Psc_SmsStorageFromName(name, &st) != 0) {
                err = 1;
                total = 0;
                used = 0;
            }
            if (i == 0 && d->countOnly && d->req.code == 59) {
                c->total = total;
                c->used = used;
            } else {
                switch (i) {
                case 0:
                    mem = &d->smsMem[0];
                    break;
                case 1:
                    mem = &d->smsMem[1];
                    break;
                case 2:
                    mem = &d->smsMem[2];
                    break;
                default:
                    mem = 0;
                }
                if (Psc_SmsStorageFromName(name, mem) != 0)
                    *mem = 6;
            }
            if (err)
                d->err = 1;
            else
                d->ok = 1;
        }
    } else if (**p == '(') {
        *p += 2;
        for (j = 0; j < 2; j++) {
            done = 0;
            do {
                GPhoneParse_QuotedString(p, status, name, sizeof name, 0);
                if (Psc_SmsStorageFromName(name, &st) == 0) {
                    switch (j) {
                    case 0:
                        k = 0;
                        break;
                    case 1:
                        k = 1;
                        break;
                    case 2:
                        k = 2;
                        break;
                    default:
                        k = 2;
                    }
                    r->mask[k] |= 1 << st;
                }
                if (**p != ',')
                    done = 1;
                else
                    (*p)++;
            } while (*status == 1 && !done);
            while (*status == 1 && GPhoneParse_Char(p, status, '(') == 0 && **p != 0)
                (*p)++;
        }
        if (*status != 1)
            d->err = 1;
    }
}
