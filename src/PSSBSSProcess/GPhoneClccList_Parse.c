/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClcc {
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int hasClass : 1;
    unsigned int hasMode : 1;
    unsigned int : 28;
    char number[0xa4];
    int type;
    char alpha[0xa4];
    int cls;
    int f154;
    int mode;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_Skip(char **p, int *status) __asm__("FUN_08163984");
int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163a2a");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
unsigned int strlen(const char *s) __asm__("FUN_080468d0");
char *strcpy(char *d, const char *s) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void GPhoneClccList_Clear(struct GPhoneClcc *l) __asm__("FUN_081a2554");

extern const char s_empty[] __asm__("d_0835a550");

void GPhoneClccList_Parse(struct GPhoneClcc *l, char **line, int *status, int (*conv)(const char *in, int len, char *out, int max), void **clcc, int **cls, int **mode) __asm__("FUN_081a2578");

void GPhoneClccList_Parse(struct GPhoneClcc *l, char **line, int *status, int (*conv)(const char *in, int len, char *out, int max), void **clcc, int **cls, int **mode)
{
    char alpha[0xa1];
    char number[0xa1];
    char *p;
    char *q;
    int more, valid;

    alpha[0] = s_empty[0];
    memset(alpha + 1, 0, sizeof alpha - 1);
    p = number;
    p[0] = s_empty[0];
    memset(p + 1, 0, sizeof number - 1);
    valid = 0;
    q = p;
    more = 0;
    if (clcc != 0)
        *clcc = 0;
    if (cls != 0)
        *cls = 0;
    if (mode != 0)
        *mode = 0;
    if (GPhoneParse_Char(line, status, '(') != 0) {
        *status = 2;
        GPhoneParse_UInt(line, status, &l->mode, ',');
        if (*status == 1) {
            l->hasMode = 1;
            if (mode != 0)
                *mode = &l->mode;
        } else
            l->hasMode = 0;
        return;
    }
    if (**line == '"') {
        valid = 1;
        if (GPhoneParse_QuotedString(line, status, p, sizeof number, ',') != 0)
            more = 1;
    } else if (GPhoneParse_String(line, status, p, sizeof number, ',') != 0) {
        more = 1;
        if (p[0] == '+' || strlen(p) > 1)
            valid = 1;
    } else
        valid = 1;
    if (valid) {
        strcpy(l->number, number);
        if (more) {
            GPhoneParse_Skip(line, status);
            if (GPhoneParse_UInt(line, status, &l->type, ',') != 0
                && GPhoneParse_Int(line, status, 0, ',') != 0
                && GPhoneParse_Int(line, status, 0, ',') != 0) {
                if (**line == '"')
                    GPhoneParse_QuotedString(line, status, alpha, sizeof alpha, ',');
                else
                    GPhoneParse_String(line, status, alpha, sizeof alpha, ',');
            }
        }
        if (conv != 0) {
            if (conv(alpha, -1, l->alpha, sizeof alpha) != 0)
                alpha[0] = 0;
        } else
            StarRec_PAL_strncpy(l->alpha, alpha, sizeof alpha);
        if (*status == 1) {
            l->valid = 1;
            if (clcc != 0)
                *clcc = l->number;
        } else
            GPhoneClccList_Clear(l);
    } else {
        GPhoneParse_UInt(&q, status, &l->cls, 0);
        GPhoneParse_UInt(line, status, &l->f154, 0);
        if (*status == 1) {
            l->hasClass = 1;
            if (cls != 0)
                *cls = &l->cls;
        } else
            l->hasClass = 0;
    }
}
