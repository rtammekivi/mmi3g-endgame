/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscOper {
    int valid;
    unsigned int mode;
    char pad8[0x10 - 0x8];
    char name[0x34 - 0x10];
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x50c - 0x8];
    struct PscOper oper;
    char pad540[0x10c3 - 0x540];
    unsigned char ucs2;
};

extern const char empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int FUN_08046bc4(const char *src, int len, char *dst, int max) __asm__("FUN_08046bc4");
int FUN_080485cc(const char *src, int len, char *dst, int max) __asm__("FUN_080485cc");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct PscOper *in) __asm__("FUN_0815c4b4");

void Psc_UrcCops(struct Psc *d, char **p, int *status) __asm__("FUN_081849d4");

void Psc_UrcCops(struct Psc *d, char **p, int *status)
{
    char raw[105];
    char name[105];
    unsigned int format = 0;

    raw[0] = empty[0];
    memset(raw + 1, 0, sizeof raw - 1);
    name[0] = empty[0];
    memset(name + 1, 0, sizeof name - 1);
    if (GPhoneParse_UInt(p, status, &d->oper.mode, ',') != 0) {
        if (GPhoneParse_UInt(p, status, &format, ',') != 0) {
            GPhoneParse_QuotedString(p, status, raw, sizeof raw, 0);
            if (d->ucs2 & 1) {
                if (FUN_08046bc4(raw, -1, name, sizeof name) != 0)
                    *status = 2;
            } else {
                if (FUN_080485cc(raw, -1, name, sizeof name) != 0)
                    *status = 2;
            }
        } else
            name[0] = 0;
        d->oper.valid = 1;
    } else
        StarRec_PAL_memset(&d->oper, 0, sizeof d->oper);
    if (*status == 1 && format == 0) {
        StarRec_PAL_strncpy(d->oper.name, name, 27);
        GPhoneSrv_SetOperator(d->srv, &d->oper);
    }
}
