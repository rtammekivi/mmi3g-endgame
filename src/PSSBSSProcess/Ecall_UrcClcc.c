/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Ecall {
    unsigned int open : 1;
    unsigned int : 31;
    struct GPhoneSrv *srv;
    char pad8[0x6a8 - 0x8];
    int lineSeen[(0x864 - 0x6a8) / 4];
    char clcc[4];
};

extern const char empty[] __asm__("d_0835a12e+6");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int FUN_081a2454(void *t) __asm__("FUN_081a2454");

void Ecall_UrcClcc(struct Ecall *h, char **line, int *status) __asm__("FUN_081a05b4");

void Ecall_UrcClcc(struct Ecall *h, char **line, int *status)
{
    char number[161];
    char alpha[105];
    char name[161];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat = 0;
    unsigned int mode = 0;
    unsigned int mpty = 0;
    unsigned int type = 0;
    unsigned int state = 10;
    char *pnumber = 0;
    char *palpha;
    char *pname;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    palpha = alpha;
    palpha[0] = empty[0];
    memset(palpha + 1, 0, sizeof alpha - 1);
    pname = 0;
    GPhoneParse_UInt(line, status, &id, ',');
    GPhoneParse_UInt(line, status, &dir, ',');
    GPhoneParse_UInt(line, status, &stat, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    if (GPhoneParse_UInt(line, status, &mpty, ',') != 0) {
        GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        pnumber = number;
        if (GPhoneParse_UInt(line, status, &type, ',') != 0) {
            GPhoneParse_QuotedString(line, status, palpha, sizeof alpha, 0);
            if (FUN_08046bc4(palpha, -1, name, sizeof name) != 0)
                *status = 2;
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
        GPhoneSrv_SetLineState(h->srv, id, state);
        GPhoneSrv_SetLine(h->srv, id, pnumber, type, pname);
        GPhoneSrv_SetLineAttrA(h->srv, id, dir);
        GPhoneSrv_SetLineAttrB(h->srv, id, mode);
        GPhoneSrv_SetLineAttrC(h->srv, id, mpty);
        h->lineSeen[id] = 1;
    }
    FUN_081a2454(h->clcc);
}
