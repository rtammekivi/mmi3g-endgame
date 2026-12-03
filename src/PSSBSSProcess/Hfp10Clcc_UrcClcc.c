/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct HfpClip {
    char number[0xa4];
    unsigned int type;
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x98 - 0x8];
    int charset;
    char pad9c[0x390 - 0x9c];
    int lineSeen[(0x588 - 0x390) / 4];
    char timer[0x5d4 - 0x588];
    char clip[0x730 - 0x5d4];
    char ccwa[4];
};

extern const char empty[] __asm__("d_083595e9+3");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
struct HfpClip *FUN_081a2536(void *c) __asm__("FUN_081a2536");
struct HfpClip *FUN_081a287e(void *c) __asm__("FUN_081a287e");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_Number(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163e90");
int Ucs2Hex_IsAsciiHex(const char *s) __asm__("FUN_08163fa0");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int FUN_081a2454(void *t) __asm__("FUN_081a2454");

void Hfp10Clcc_UrcClcc(struct Hfp10Clcc *d, char **line, int *status) __asm__("FUN_08197e08");

void Hfp10Clcc_UrcClcc(struct Hfp10Clcc *d, char **line, int *status)
{
    char number[161];
    char name[161];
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
    struct HfpClip *clip;
    struct HfpClip *ccwa;

    int st;
    int none;
    char *pn;

    type = mpty = mode = stat = 0;
    state = 10;
    pnumber = 0;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    pn = name;
    *pn = empty[0];
    memset(pn + 1, 0, sizeof name - 1);
    clip = FUN_081a2536(d->clip);
    ccwa = FUN_081a287e(d->ccwa);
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
        if (**line == '"')
            GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        else
            GPhoneParse_Number(line, status, number, sizeof number, ',');
        if (*status != 1) {
            *status = 1;
            GPhoneParse_SkipTo(line, status, 1, ',');
        } else
            pnumber = number;
        if (GPhoneParse_UInt(line, status, &type, ',') == 0)
            *status = 1;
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
            if (pnumber == 0 && clip != 0) {
                type = clip->type;
                pnumber = clip->number;
            }
            break;
        case 5:
            state = 7;
            mt = 1;
            if (pnumber == 0 && ccwa != 0) {
                type = ccwa->type;
                pnumber = ccwa->number;
            }
            break;
        }
        if (pnumber != 0) {
            if (pnumber[0] == 0)
                pnumber = 0;
            else if (d->charset == 4 && Ucs2Hex_IsAsciiHex(pnumber) != 0) {
                if (FUN_08046bc4(pnumber, -1, name, sizeof name) != 0)
                    pnumber = 0;
                else
                    pnumber = name;
            }
        }
        if (type == 0x80 || pnumber == 0)
            type = 0;
        __asm__ volatile ("");
        GPhoneSrv_SetLineState(d->srv, id, state);
        if ((pnumber == 0) <= 0)
            GPhoneSrv_SetLine(d->srv, id, pnumber, type, 0);
        if (noDir == 0)
            GPhoneSrv_SetLineAttrA(d->srv, id, dir);
        else
            GPhoneSrv_SetLineAttrA(d->srv, id, mt);
        GPhoneSrv_SetLineAttrB(d->srv, id, mode);
        GPhoneSrv_SetLineAttrC(d->srv, id, mpty);
        d->lineSeen[id] = 1;
    }
    FUN_081a2454(d->timer);
}
