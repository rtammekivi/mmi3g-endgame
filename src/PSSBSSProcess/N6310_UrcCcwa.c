/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    int state;
    int id;
    char text[0xa1];
    char padA9[0xac - 0xa9];
    unsigned int type;
    char name[0xa1];
    char pad151[0x16c - 0x151];
};

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2fc - 0x8];
    int waiting;
    char timer[0x384 - 0x300];
    char ind[4];
};

extern const char n6310_empty[] __asm__("d_08356b14");
extern char n6310_s_empty[] __asm__("d_0835697b+1");

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void N6310_UrcCcwa(struct N6310 *h, char **line, int *status) __asm__("FUN_081776a8");

void N6310_UrcCcwa(struct N6310 *h, char **line, int *status)
{
    char buf[0xa1];
    unsigned int type;
    struct GPhoneSrvLine *lines;

    buf[0] = n6310_empty[0];
    memset(buf + 1, 0, sizeof(buf) - 1);
    if (**line == '(')
        *status = 2;
    else if (**line == '"') {
        GPhoneParse_QuotedString(line, status, buf, 0xa1, ',');
        GPhoneParse_UInt(line, status, &type, 0);
        if (*status == 1) {
            GPhoneSrv_GetCalls(h->srv, &lines);
            if (lines[1].state == 7 && StarRec_PAL_strcmp(lines[1].text, buf) != 0) {
                GPhoneSrv_SetLineState(h->srv, 2, 0);
                GPhoneSrv_SetLine(h->srv, 2, n6310_s_empty, 0, n6310_s_empty);
                GPhoneSrv_SyncLines(h->srv);
            }
            GPhoneSrv_SetLineState(h->srv, 2, 7);
            h->waiting = 1;
            GPhoneSrv_SetLine(h->srv, 2, buf, type, 0);
        }
        GPhoneInd_AtStart(h->ind);
        Timer_Start(h->timer, 25000);
    } else
        *status = 2;
}
