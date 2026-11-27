/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    int id;
    char text[0xa1];
    char pad[0x16c - 0xa9];
};

struct IphoneCcwa {
    char number[0xa4];
    unsigned int type;
    int pada8;
    char name[4];
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x98 - 0x8];
    int charset;
    char pad9c[0x350 - 0x9c];
    char timer[0x3d4 - 0x350];
    char ind[0x9dc - 0x3d4];
    char ccwa[4];
};

extern char s_empty[] __asm__("d_08359863+1");

void FUN_081a28c0(void *c, char **p, int *status, int (*conv)(), struct IphoneCcwa **ccwa, int a, int b) __asm__("FUN_081a28c0");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
void FUN_081a289c(void *c) __asm__("FUN_081a289c");

void Iphone_UrcCcwa(struct Iphone *h, char **line, int *status) __asm__("FUN_0819ad38");

void Iphone_UrcCcwa(struct Iphone *h, char **line, int *status)
{
    struct IphoneCcwa *ccwa = 0;
    struct GPhoneSrvLine *lines;

    if (h->charset == 4)
        FUN_081a28c0(h->ccwa, line, status, FUN_08046bc4, &ccwa, 0, 0);
    else if (h->charset == 11)
        FUN_081a28c0(h->ccwa, line, status, 0, &ccwa, 0, 0);
    else
        FUN_081a28c0(h->ccwa, line, status, gsm0_To_utf8, &ccwa, 0, 0);
    if (ccwa != 0) {
        GPhoneSrv_GetCalls(h->srv, &lines);
        if (lines[1].state == 7 && StarRec_PAL_strcmp(lines[1].text, ccwa->number) != 0) {
            GPhoneSrv_SetLineState(h->srv, 2, 0);
            GPhoneSrv_SetLine(h->srv, 2, s_empty, 0, s_empty);
            GPhoneSrv_SyncLines(h->srv);
        }
        GPhoneSrv_SetLineState(h->srv, 2, 7);
        GPhoneSrv_SetLine(h->srv, 2, ccwa->number, ccwa->type, ccwa->name);
        GPhoneInd_AtStart(h->ind);
        Timer_Start(h->timer, 25000);
    } else
        *status = 2;
    FUN_081a289c(h->ccwa);
}
