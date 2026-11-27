/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneOper {
    int stat;
    char mccMnc[8];
    char longName[36];
};

struct GPhoneReq {
    int id;
    int code;
    struct GPhoneOper *buf;
    unsigned int count;
    char pad10[76 - 16];
};

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
    unsigned short count;
    char pad5e[0x1b4 - 0x5e];
    unsigned char flags[0x3d8 - 0x1b4];
    char job[0x5ac - 0x3d8];
    struct GPhoneSrvOperIn oper;
};

extern char empty[] __asm__("d_08356f45+3");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, void *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");

void Mds_UrcCops(struct Mds *d, char **line, int *status) __asm__("FUN_0817b2b8");

void Mds_UrcCops(struct Mds *d, char **line, int *status)
{
    unsigned short *count = &d->count;
    struct GPhoneReq *req = &d->req;
    unsigned int n = 0;
    char name[27];
    int fmt = -1;
    unsigned int stat = 0;

    name[0] = empty[0];
    memset(name + 1, 0, 26);
    if ((unsigned char)(**line - '0') <= 9) {
        d->oper.mccMnc[0] = 0;
        d->oper.longName[0] = 0;
        d->oper.shortName[0] = 0;
        if (GPhoneParse_UInt(line, status, &d->oper.code, ',') != 0
            && GPhoneParse_UInt(line, status, &fmt, ',') != 0) {
            if (**line == '"')
                GPhoneParse_QuotedString(line, status, name, 27, 0);
            else
                GPhoneParse_String(line, status, name, 27, 0);
        }
        if (*status == 1) {
            if (fmt == 0)
                StarRec_PAL_strncpy(d->oper.longName, name, 27);
            else if (fmt == 1)
                StarRec_PAL_strncpy(d->oper.shortName, name, 9);
            else if (fmt == 2)
                StarRec_PAL_strncpy(d->oper.mccMnc, name, 8);
            GPhoneFlags_SetBit(d->flags, 20, 1);
            GPhoneSrv_SetOperator(d->srv, &d->oper);
        }
        return;
    }
    if (GPhoneJob_GetState(d->job) != 3 || req->code != 36) {
        *status = 2;
        return;
    }
    do {
        n = *count;
        if (n >= req->count)
            break;
        if (GPhoneParse_Char(line, status, '(') == 0)
            break;
        GPhoneParse_UInt(line, status, &stat, ',');
        stat++;
        if (stat > 4)
            *status = 2;
        else
            req->buf[n].stat = stat;
        GPhoneParse_QuotedString(line, status, req->buf[n].longName, 27, ',');
        GPhoneParse_SkipTo(line, status, 1, ',');
        GPhoneParse_QuotedString(line, status, req->buf[n].mccMnc, 8, ',');
        if (*status == 1)
            (*count)++;
        GPhoneParse_SkipTo(line, status, 1, ')');
    } while (GPhoneParse_Char(line, status, ',') != 0);
}
