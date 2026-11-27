/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsClip {
    char number[0xa4];
    unsigned int type;
};

struct Mds {
    unsigned int f0 : 2;
    unsigned int urcPending : 1;
    unsigned int : 29;
    struct GPhoneSrv *srv;
    char pad8[0x58c - 0x8];
    int lineSeen[(0x77c - 0x58c) / 4];
    char clcc[0x7c8 - 0x77c];
    char clip[0x924 - 0x7c8];
    char ccwa[4];
};

extern const char empty[] __asm__("d_08356f45+3");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
struct MdsClip *FUN_081a2536(void *c) __asm__("FUN_081a2536");
struct MdsClip *FUN_081a287e(void *c) __asm__("FUN_081a287e");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int FUN_081a2454(void *t) __asm__("FUN_081a2454");

void Mds_UrcClcc(struct Mds *h, char **line, int *status) __asm__("FUN_0817aa90");

void Mds_UrcClcc(struct Mds *h, char **line, int *status)
{
    char number[161];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat;
    unsigned int mode;
    unsigned int mpty;
    unsigned int type;
    int noDir = 0;
    unsigned int mt = 0;
    unsigned int state;
    char *pnumber;
    struct MdsClip *clip;
    struct MdsClip *ccwa;
    int st;

    type = mpty = mode = stat = 0;
    state = 10;
    pnumber = 0;
    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    clip = FUN_081a2536(h->clip);
    ccwa = FUN_081a287e(h->ccwa);
    GPhoneParse_UInt(line, status, &id, ',');
    st = *status;
    if (st == 1) {
        GPhoneParse_UInt(line, status, &dir, ',');
        if (*status != 1) {
            *status = st;
            GPhoneParse_SkipTo(line, status, 1, ',');
            noDir = 1;
        }
    }
    GPhoneParse_UInt(line, status, &stat, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    if (GPhoneParse_UInt(line, status, &mpty, ',') != 0) {
        GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        pnumber = number;
        GPhoneParse_UInt(line, status, &type, ',');
    } else if (stat == 4) {
        if (clip != 0) {
            type = clip->type;
            pnumber = clip->number;
        }
    } else if (stat == 5) {
        if (ccwa != 0) {
            type = ccwa->type;
            pnumber = ccwa->number;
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
            mt = 0;
            break;
        case 3:
            state = 3;
            mt = 0;
            break;
        case 4:
            state = 4;
            mt = 1;
            break;
        case 5:
            state = 7;
            mt = 1;
            break;
        }
        if (pnumber != 0 && pnumber[0] == 0)
            pnumber = 0;
        if (type == 0x80)
            type = 0;
        GPhoneSrv_SetLineState(h->srv, id, state);
        GPhoneSrv_SetLine(h->srv, id, pnumber, type, 0);
        if (noDir == 0)
            GPhoneSrv_SetLineAttrA(h->srv, id, dir);
        else
            GPhoneSrv_SetLineAttrA(h->srv, id, mt);
        GPhoneSrv_SetLineAttrB(h->srv, id, mode);
        GPhoneSrv_SetLineAttrC(h->srv, id, mpty);
        h->lineSeen[id] = 1;
        if (h->urcPending && state == 2)
            h->urcPending = 0;
    }
    FUN_081a2454(h->clcc);
}
