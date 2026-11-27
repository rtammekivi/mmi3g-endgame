/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneBuf {
    char *buf;
    unsigned int len;
};

struct GPhoneInfoReq {
    int id;
    unsigned int code;
    struct GPhoneBuf out;
};

struct GPhoneInfo {
    unsigned int open : 1;
    unsigned int : 31;
    void *srv;
    void *job;
    struct GPhoneInfoReq *req;
    struct GPhoneBuf resp;
    char pad18[0x4c - 0x18];
    int len;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_SkipSpaces(char **p, int *status) __asm__("FUN_08163984");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

void GPhoneInfo_Parse(struct GPhoneInfo *i, char **line, int *status) __asm__("FUN_081a5e30");

void GPhoneInfo_Parse(struct GPhoneInfo *i, char **line, int *status)
{
    struct GPhoneBuf *b = &i->req->out;
    if (i->job == 0 || GPhoneJob_GetState(i->job) != 3) {
        *status = 2;
        return;
    }
    GPhoneParse_SkipSpaces(line, status);
    do {
        if (i->len != 0) {
            if ((int)(b->len - i->len) <= 2)
                return;
            b->buf[i->len++] = '\r';
            b->buf[i->len++] = '\n';
            b->buf[i->len] = 0;
        }
        if ((int)(b->len - i->len) <= 1)
            return;
        if (**line == '"')
            GPhoneParse_QuotedString(line, status, b->buf + i->len, b->len - i->len, 0);
        else
            GPhoneParse_String(line, status, b->buf + i->len, b->len - i->len, 0);
        i->len += StarRec_PAL_strlen(b->buf + i->len);
    } while (GPhoneParse_Char(line, status, ',') != 0);
}
