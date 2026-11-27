/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscSmsEntry {
    unsigned int index;
    unsigned int stat;
    char addr[0x124 - 0x8];
    unsigned int len;
};

struct PscSlot {
    int id;
    int code;
    void *arg;
    int cls;
    struct PscSmsEntry *list;
};

struct Psc {
    unsigned int flags;
    char pad4[0xc - 0x4];
    struct PscSlot slot;
    char pad20[0x58 - 0x20];
    unsigned short count;
    char pad5a[0x1cc - 0x5a];
    char tasks[0x39c - 0x1cc];
    int jobState;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneTask_Restart(void *l, void *job) __asm__("FUN_081635b0");

void Psc_UrcCmgl(struct Psc *d, char **p, int *status) __asm__("FUN_08184164");

void Psc_UrcCmgl(struct Psc *d, char **p, int *status)
{
    unsigned int idx = 0;
    unsigned int stat = 0;
    unsigned short *count = &d->count;
    struct PscSlot *slot = &d->slot;
    struct PscSmsEntry *e;

    if (d->jobState != 3 || (slot->code != 57 && slot->code != 55)) {
        d->flags |= 8;
        return;
    }
    e = &slot->list[*count];
    GPhoneParse_UInt(p, status, &idx, ',');
    GPhoneParse_UInt(p, status, &stat, ',');
    if (**p == '"')
        GPhoneParse_QuotedString(p, status, e->addr, 41, ',');
    else {
        GPhoneParse_SkipTo(p, status, 1, ',');
        e->addr[0] = 0;
    }
    GPhoneParse_UInt(p, status, &e->len, 0);
    if (*status == 1) {
        if (stat > 3) {
            stat = 5;
            idx = 0;
            e->addr[0] = 0;
        }
        e->stat = stat;
        e->index = idx;
    } else
        d->flags |= 2;
    GPhoneTask_Restart(d->tasks, &d->jobState);
}
