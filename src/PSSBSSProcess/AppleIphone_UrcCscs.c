/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[4];
    int charset;
    char pad9c[0x2d0 - 0x9c];
    char job[0x2f0 - 0x2d0];
    char cmd[32];
};

extern const char empty[] __asm__("d_08359dc1+3");
extern char s_gsm[] __asm__("d_08359dc1+167");
extern const char s_ucs2[] __asm__("s_08359e6c");
extern const char s_utf_8[] __asm__("s_08359e74");
extern const char s_utf8[] __asm__("s_08359e7c");
extern const char s_cscsUcs2[] __asm__("s_08359e84");
extern const char s_cscsUtf_8[] __asm__("s_08359e94");
extern const char s_cscsUtf8[] __asm__("s_08359ea8");
extern const char s_cscsGsm[] __asm__("s_08359eb8");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, int sep) __asm__("FUN_08163b5c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int *GPhoneSrv_GetModel(struct GPhoneSrv *d) __asm__("FUN_0815b360");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct AppleIphone *h, unsigned int status), struct AppleIphone *h) __asm__("FUN_081672e4");
void AppleIphone_CscsDone(struct AppleIphone *h, unsigned int status) __asm__("FUN_0819c65c");

void AppleIphone_UrcCscs(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e004");

void AppleIphone_UrcCscs(struct AppleIphone *h, char **line, int *status)
{
    char cs[10];
    register int sep __asm__ ("r12") = 0;
    int more;
    register int *model __asm__ ("r10");

    __asm__ ("" : "+r" (sep));
    cs[0] = empty[0];
    memset(&cs[1], 0, 9);
    model = GPhoneSrv_GetModel(h->srv);
    if (GPhoneParse_Char(line, status, '(') != 0) {
        do {
            more = GPhoneParse_QuotedString(line, status, cs, 10, ',');
            if (StarRec_PAL_strcmp(s_gsm, cs) == 0)
                GPhoneFlags_SetBit(h->flags, 24, 1);
            else if (StarRec_PAL_strcmp(s_ucs2, cs) == 0)
                GPhoneFlags_SetBit(h->flags, 25, 1);
            else if (StarRec_PAL_strcmp(s_utf_8, cs) == 0)
                GPhoneFlags_SetBit(h->flags, 27, 1);
            else if (StarRec_PAL_strcmp(s_utf8, cs) == 0)
                GPhoneFlags_SetBit(h->flags, 26, 1);
        } while (more == 1);
        if (model[0] == 9 && model[1] == 1 && model[2] == 4) {
            GPhoneFlags_SetBit(h->flags, 26, 0);
            GPhoneFlags_SetBit(h->flags, 27, 0);
            GPhoneFlags_SetBit(h->flags, 25, 0);
        }
        return;
    }
    GPhoneParse_QuotedString(line, status, cs, 10, sep);
    if (StarRec_PAL_strcmp(s_gsm, cs) == 0)
        h->charset = sep;
    else if (StarRec_PAL_strcmp(s_ucs2, cs) == 0)
        h->charset = 4;
    else if (StarRec_PAL_strcmp(s_utf_8, cs) == 0 || StarRec_PAL_strcmp(s_utf8, cs) == 0)
        h->charset = 11;
    else {
        if (GPhoneFlags_TestBit(h->flags, 25) != 0) {
            StarRec_PAL_sprintf(h->cmd, s_cscsUcs2);
            h->charset = 4;
        } else if (GPhoneFlags_TestBit(h->flags, 27) != 0) {
            StarRec_PAL_sprintf(h->cmd, s_cscsUtf_8);
            h->charset = 11;
        } else if (GPhoneFlags_TestBit(h->flags, 26) != 0) {
            StarRec_PAL_sprintf(h->cmd, s_cscsUtf8);
            h->charset = 11;
        } else {
            StarRec_PAL_sprintf(h->cmd, s_cscsGsm);
            h->charset = sep;
        }
        if (GPhoneJob_Start(h->job, h->cmd, 500, 0, 5000, AppleIphone_CscsDone, h) != 0)
            *status = 2;
    }
}
