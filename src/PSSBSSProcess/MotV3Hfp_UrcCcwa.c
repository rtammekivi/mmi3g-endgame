/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2fc - 0x8];
    char timer[0x380 - 0x2fc];
    char ind[4];
};

extern char s_empty[] __asm__("d_083589b8");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void MotV3Hfp_UrcCcwa(struct MotV3Hfp *d, char **p, int *status) __asm__("FUN_0818f41c");

void MotV3Hfp_UrcCcwa(struct MotV3Hfp *d, char **p, int *status)
{
    char number[0xa1];
    int type;

    number[0] = s_empty[0];
    memset(number + 1, 0, sizeof number - 1);
    if (**p == '(') {
        *status = 2;
    } else if (**p == '"') {
        GPhoneParse_QuotedString(p, status, number, sizeof number, ',');
        GPhoneParse_UInt(p, status, &type, 0);
        if (*status == 1) {
            GPhoneSrv_SetLineState(d->srv, 2, 7);
            GPhoneSrv_SetLine(d->srv, 2, number, type, 0);
        }
        GPhoneInd_AtStart(d->ind);
        Timer_Start(d->timer, 25000);
    } else {
        *status = 2;
    }
}
