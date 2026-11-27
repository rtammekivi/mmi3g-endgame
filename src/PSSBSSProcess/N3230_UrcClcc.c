/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct N3230Clip {
    char number[0xa4];
    unsigned int type;
    char name[4];
};

struct N3230Ccwa {
    char number[0xa4];
    unsigned int type;
    int cls;
    char name[4];
};

struct N3230 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2f8 - 0x8];
    int lineSeen[(0x4b4 - 0x2f8) / 4];
    char clcc[0x500 - 0x4b4];
    char clip[0x65c - 0x500];
    char ccwa[4];
};

extern const char empty[] __asm__("d_0835678c");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
struct N3230Clip *FUN_081a2536(void *c) __asm__("FUN_081a2536");
struct N3230Ccwa *FUN_081a287e(void *c) __asm__("FUN_081a287e");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int FUN_081a2454(void *t) __asm__("FUN_081a2454");

void N3230_UrcClcc(struct N3230 *h, char **line, int *status) __asm__("FUN_08175228");

void N3230_UrcClcc(struct N3230 *h, char **line, int *status)
{
    char number[161];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat = 0;
    unsigned int mode = 0;
    unsigned int mpty = 0;
    unsigned int type = 0;
    unsigned int state = 10;
    char *pnumber = 0;
    char *pname;
    struct N3230Clip *clip;
    struct N3230Ccwa *ccwa;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    pname = 0;
    clip = FUN_081a2536(h->clip);
    ccwa = FUN_081a287e(h->ccwa);
    GPhoneParse_UInt(line, status, &id, ',');
    GPhoneParse_UInt(line, status, &dir, ',');
    GPhoneParse_UInt(line, status, &stat, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    if (GPhoneParse_UInt(line, status, &mpty, ',') != 0) {
        GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        pnumber = number;
        GPhoneParse_UInt(line, status, &type, ',');
        if (stat == 4) {
            if (clip != 0)
                pname = clip->name;
        } else if (stat == 5) {
            if (ccwa != 0)
                pname = ccwa->name;
        }
    } else {
        if (stat == 4) {
            if (clip != 0) {
                type = clip->type;
                pnumber = clip->number;
                pname = clip->name;
            }
        } else if (stat == 5) {
            if (ccwa != 0) {
                type = ccwa->type;
                pnumber = ccwa->number;
                pname = ccwa->name;
            }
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
