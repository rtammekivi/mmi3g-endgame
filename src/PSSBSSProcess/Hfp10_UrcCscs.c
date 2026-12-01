/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvType {
    char pad0[0x30];
    int forceGsm;
};

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x9c - 0x8];
    unsigned char flags[4];
    int charset;
    char pada4[0x2d4 - 0xa4];
    char job[0x2f4 - 0x2d4];
    char cmd[32];
};

extern const char empty[] __asm__("d_083561fa+2");
extern char s_gsm[] __asm__("d_08356420");
extern const char s_ucs2[] __asm__("s_08356424");
extern const char s_utf_8[] __asm__("s_0835642c");
extern const char s_utf8[] __asm__("s_08356434");
extern const char s_cscsUcs2[] __asm__("s_0835643c");
extern const char s_cscsUtf_8[] __asm__("s_0835644c");
extern const char s_cscsUtf8[] __asm__("s_08356460");
extern const char s_cscsGsm[] __asm__("s_08356470");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, int sep) __asm__("FUN_08163b5c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
struct GPhoneSrvType *GPhoneSrv_GetType(struct GPhoneSrv *d) __asm__("FUN_0815b37a");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct Hfp10 *h, unsigned int status), struct Hfp10 *h) __asm__("FUN_081672e4");
void Hfp10_CscsDone(struct Hfp10 *h, unsigned int status) __asm__("FUN_08171c68");

void Hfp10_UrcCscs(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08173198");

void Hfp10_UrcCscs(struct Hfp10 *h, char **line, int *status)
{
    char cs[10];
    int sep = 0;
    int more;

    cs[0] = empty[0];
    memset(cs + 1, 0, 9);
    __asm__ ("" : "+r" (sep));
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
        return;
    }
    GPhoneParse_QuotedString(line, status, cs, 10, sep);
    if (GPhoneSrv_GetType(h->srv)->forceGsm == 0 && StarRec_PAL_strcmp(s_gsm, cs) == 0)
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
            h->charset = 0;
        }
        if (GPhoneJob_Start(h->job, h->cmd, 500, 0, 5000, Hfp10_CscsDone, h) != 0)
            *status = 2;
    }
}
