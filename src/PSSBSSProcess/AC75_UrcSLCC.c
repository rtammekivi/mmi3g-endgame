/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int : 29;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
    char pad1c[0xc4c - 0x1c];
    int lineSeen[(0xebc - 0xc4c) / 4];
    char ring[4];
};

extern const char empty[] __asm__("d_08355c91+3");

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

void AC75_UrcSLCC(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d980");

void AC75_UrcSLCC(struct AC75 *d, char **line, int *status, int idx)
{
    char number[161];
    char text[105];
    char name[161];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat = 0;
    unsigned int mode = 0;
    unsigned int mpty = 0;
    unsigned int tone = 0;
    unsigned int type = 0;
    unsigned int state = 10;
    char *pnumber = 0;
    char *ptext;
    char *pname;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    ptext = text;
    ptext[0] = empty[0];
    memset(ptext + 1, 0, sizeof text - 1);
    pname = 0;
    GPhoneParse_UInt(line, status, &id, ',');
    GPhoneParse_UInt(line, status, &dir, ',');
    GPhoneParse_UInt(line, status, &stat, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    GPhoneParse_UInt(line, status, &mpty, ',');
    if (GPhoneParse_UInt(line, status, &tone, ',') != 0) {
        GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        pnumber = number;
        if (GPhoneParse_UInt(line, status, &type, ',') != 0) {
            GPhoneParse_QuotedString(line, status, ptext, sizeof text, 0);
            if (FUN_08046bc4(ptext, -1, name, sizeof name) == 0)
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
        case 6:
            state = 8;
            break;
        case 7:
            state = 9;
            break;
        }
        GPhoneSrv_SetLineState(d->srv, id, state);
        GPhoneSrv_SetLine(d->srv, id, pnumber, type, pname);
        GPhoneSrv_SetLineAttrA(d->srv, id, dir);
        GPhoneSrv_SetLineAttrB(d->srv, id, mode);
        GPhoneSrv_SetLineAttrC(d->srv, id, mpty);
        d->lineSeen[id] = 1;
        if (d->b2 && state == 2)
            d->b2 = 0;
    }
    FUN_081a2454(d->ring);
}
