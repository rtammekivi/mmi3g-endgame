/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    int code;
    void *arg;
    char pad[76 - 12];
};

struct GPhoneBuf {
    char *buf;
    unsigned int len;
    char pad[52];
};

struct AC75 {
    char pad0[4];
    char rev[10];
    char build[10];
    char pad18[0x28 - 0x18];
    struct GPhoneReq chan[2];
    struct GPhoneBuf resp[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");

void AC75_UrcRevision(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816d214");

void AC75_UrcRevision(struct AC75 *d, char **line, int *status, int idx)
{
    struct GPhoneBuf *p = &d->resp[idx];
    unsigned int n;

    if (GPhoneJob_GetState(d->job[idx]) == 3 && d->chan[idx].code == 51) {
        StarRec_PAL_strncpy(p->buf, *line, p->len);
        n = StarRec_PAL_strlen(*line);
        p->len = n >= p->len ? n + 1 : 0;
    } else {
        GPhoneParse_String(line, status, d->rev, 10, '.');
        if (*status == 1)
            GPhoneParse_String(line, status, d->build, 10, 0);
    }
}
