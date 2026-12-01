/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSmsCenter {
    int type;
    char number[81];
};

struct GPhoneSmsReq {
    int id;
    int code;
    struct GPhoneSmsCenter *center;
};

struct GPhoneSms {
    int open;
    int err;
    char pad08[0x10 - 0x08];
    int unexpected;
    char pad14[0x130 - 0x14];
    struct GPhoneSmsReq *req;
    char pad134[0x2ac - 0x134];
    int mode;
};

extern const char s_empty[] __asm__("s_0835ab94");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int CSet_GsmToUtf8(const char *src, int len, char *dst, int size) __asm__("FUN_08046bc4");
int CSet_Ucs2HexToUtf8(const char *src, int len, char *dst, int size) __asm__("FUN_08046844");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");

void GPhoneSms_ParseCsca(struct GPhoneSms *s, char **line, int *status) __asm__("FUN_081a7220");

void GPhoneSms_ParseCsca(struct GPhoneSms *s, char **line, int *status0)
{
    register int *status __asm__("r9") = status0;
    struct GPhoneSmsReq *req = s->req;
    struct GPhoneSmsCenter *c;
    char buf[81];
    buf[0] = s_empty[0];
    memset(buf + 1, 0, sizeof buf - 1);

    if (req == 0 || (c = req->center, req->code != 60)) {
        s->unexpected = 1;
        *status = 2;
    } else {
        if (GPhoneParse_QuotedString(line, status, buf, sizeof buf, ',') != 0)
            GPhoneParse_UInt(line, status, &c->type, 0);
        if (s->mode == 1) {
            if (CSet_GsmToUtf8(buf, -1, c->number, sizeof c->number) != 0)
                *status = 2;
        } else if (s->mode == 2)
            StarRec_PAL_strcpy(c->number, buf);
        else if (CSet_Ucs2HexToUtf8(buf, StarRec_PAL_strlen(buf), c->number, sizeof c->number) != 0)
            *status = 2;
        if (*status != 1) {
            StarRec_PAL_memset(c, 0, sizeof *c);
            s->err = 1;
        }
    }
}
