/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x4cc - 0x1cc];
    char job[0x4d8 - 0x4cc];
    int lineSeen[8];
};

extern const char empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SetLineAttrA(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c406");
int GPhoneSrv_SetLineAttrB(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c440");
int GPhoneSrv_SetLineAttrC(struct GPhoneSrv *d, int idx, int v) __asm__("FUN_0815c47a");
int GPhoneTask_Restart(void *l, void *job) __asm__("FUN_081635b0");

void Psc_UrcClcc(struct Psc *h, char **line, int *status) __asm__("FUN_08183dfc");

void Psc_UrcClcc(struct Psc *h, char **line, int *status)
{
    char number[161];
    char name[41];
    unsigned int id = 0;
    unsigned int dir = 0;
    unsigned int stat = 0;
    unsigned int mode = 0;
    unsigned int mpty = 0;
    unsigned int type;
    char *pname;
    unsigned int state;

    number[0] = empty[0];
    memset(number + 1, 0, sizeof number - 1);
    type = 0;
    pname = name;
    pname[0] = empty[0];
    memset(pname + 1, 0, sizeof name - 1);
    state = 10;
    GPhoneParse_UInt(line, status, &id, ',');
    GPhoneParse_UInt(line, status, &dir, ',');
    GPhoneParse_UInt(line, status, &stat, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    if (GPhoneParse_UInt(line, status, &mpty, ',') != 0) {
        GPhoneParse_QuotedString(line, status, number, sizeof number, ',');
        if (GPhoneParse_UInt(line, status, &type, ',') != 0)
            GPhoneParse_QuotedString(line, status, name, sizeof name, 0);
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
        GPhoneSrv_SetLineState(h->srv, id, state);
        GPhoneSrv_SetLine(h->srv, id, number, type, name);
        GPhoneSrv_SetLineAttrA(h->srv, id, dir);
        GPhoneSrv_SetLineAttrB(h->srv, id, mode);
        GPhoneSrv_SetLineAttrC(h->srv, id, mpty);
        h->lineSeen[id] = 1;
    }
    GPhoneTask_Restart(h->tasks, h->job);
}
