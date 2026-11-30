/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCops {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int busy : 1;
    unsigned int : 28;
    unsigned char *flags;
};

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

extern const char s_empty[] __asm__("d_0835a6c4");
extern const char s_ucs2Prefix[] __asm__("s_0835a730");

int GPhoneCops_Parse(struct GPhoneCops *c, char **line, int *status, struct GPhoneSrvOperIn *oper) __asm__("FUN_081a2d48");

int GPhoneCops_Parse(struct GPhoneCops *c, char **line, int *status, struct GPhoneSrvOperIn *oper)
{
    char buf[105];
    int format;
    int ret;
    char *p;

    buf[0] = s_empty[0];
    memset(buf + 1, 0, 104);
    format = -1;
    ret = 0;
    oper->mode = 0;
    p = *line;
    if ((unsigned char)(*p - '0') <= 9) {
        if (GPhoneParse_UInt(line, status, &oper->code, ',') != 0
            && GPhoneParse_UInt(line, status, &format, ',') != 0) {
            if (**line == '"')
                GPhoneParse_QuotedString(line, status, buf, 105, 0);
            else
                GPhoneParse_String(line, status, buf, 105, 0);
        }
        if (*status == 1) {
            oper->mccMnc[0] = 0;
            oper->longName[0] = 0;
            oper->shortName[0] = 0;
            if (format == 0) {
                if (GPhoneFlags_TestBit(c->flags, 25) != 0 && buf == StarRec_PAL_strstr(buf, s_ucs2Prefix)) {
                    if (FUN_08046bc4(buf, -1, oper->longName, 27) != 0)
                        StarRec_PAL_strncpy(oper->longName, buf, 27);
                } else
                    StarRec_PAL_strncpy(oper->longName, buf, 27);
            } else if (format == 1) {
                if (GPhoneFlags_TestBit(c->flags, 25) != 0 && buf == StarRec_PAL_strstr(buf, s_ucs2Prefix)) {
                    if (FUN_08046bc4(buf, -1, oper->shortName, 9) != 0)
                        StarRec_PAL_strncpy(oper->shortName, buf, 9);
                } else
                    StarRec_PAL_strncpy(oper->shortName, buf, 9);
            } else if (format == 2) {
                if (GPhoneFlags_TestBit(c->flags, 25) != 0 && buf == StarRec_PAL_strstr(buf, s_ucs2Prefix)) {
                    if (FUN_08046bc4(buf, -1, oper->mccMnc, 8) != 0)
                        StarRec_PAL_strncpy(oper->mccMnc, buf, 8);
                } else
                    StarRec_PAL_strncpy(oper->mccMnc, buf, 8);
            }
            oper->mode = 1;
            GPhoneFlags_SetBit(c->flags, 20, 1);
        }
    } else {
        *line = p;
        ret = 1;
    }
    return ret;
}
