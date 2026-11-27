/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x4f0 - 0x8];
    int lineSeen[(0x6b0 - 0x4f0) / 4];
    char clcc[4];
};

extern const char empty[] __asm__("d_083585fc");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int FUN_081a2454(void *t) __asm__("FUN_081a2454");

void Hfp15_UrcClcc(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818c71c");

void Hfp15_UrcClcc(struct Hfp15 *d, char **p, int *status)
{
    char number[161];
    char name[161];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat = 0;
    unsigned int mode = 0;
    unsigned int mpty = 0;
    unsigned int type = 0;
    unsigned int state = 10;
    char *pnumber = 0;
    char *pname;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    pname = 0;
    GPhoneParse_UInt(p, status, &id, ',');
    GPhoneParse_UInt(p, status, &dir, ',');
    GPhoneParse_UInt(p, status, &stat, ',');
    GPhoneParse_UInt(p, status, &mode, ',');
    if (GPhoneParse_UInt(p, status, &mpty, ',') != 0) {
        GPhoneParse_QuotedString(p, status, number, sizeof number, ',');
        pnumber = number;
        if (GPhoneParse_UInt(p, status, &type, ',') != 0) {
            GPhoneParse_QuotedString(p, status, name, sizeof name, 0);
            pname = name;
        }
    }
    if (*status == 1 && id - 1 <= 6) {
        switch (stat) {
        case 0:
            state = 5;
            break;
        case 1:
            state = 6;
            break;
        case 2:
            state = 2;
            break;
        case 3:
            state = 3;
            break;
        case 4:
            state = 4;
            break;
        case 5:
            state = 7;
            break;
        }
        if (pnumber != 0 && pnumber[0] == 0)
            pnumber = 0;
        if (type == 0x80)
            type = 0;
        GPhoneSrv_SetLineState(d->srv, id, state);
        GPhoneSrv_SetLine(d->srv, id, pnumber, type, pname);
        GPhoneSrv_SetLineAttrA(d->srv, id, dir);
        GPhoneSrv_SetLineAttrB(d->srv, id, mode);
        GPhoneSrv_SetLineAttrC(d->srv, id, mpty);
        d->lineSeen[id] = 1;
    }
    FUN_081a2454(d->clcc);
}
