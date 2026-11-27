/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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

struct GPhoneParam {
    unsigned short count;
    char pad2[60 - 2];
};

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct AC75 {
    char pad0[0x28];
    struct GPhoneReq req[2];
    struct GPhoneParam param[2];
    char pad138[0x66c - 0x138];
    char job[2][32];
    char pad6ac[0xc6c - 0x6ac];
    char copsJob[0xc8c - 0xc6c];
    struct GPhoneSrvOperIn oper;
};

extern char empty[] __asm__("d_08355c91+3");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, void *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneJob_Restart(void *j) __asm__("FUN_081673c4");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");

void AC75_UrcCOPS(struct AC75 *d, char **line, int *status, int idx) __asm__("FUN_0816c0dc");

void AC75_UrcCOPS(struct AC75 *d, char **line, int *status, int idx)
{
    struct GPhoneReq *req = &d->req[idx];
    unsigned short *count = &d->param[idx].count;
    unsigned int n = 0;
    char name[27];
    int code = 0;
    int fmt = -1;
    unsigned int stat = 0;

    name[0] = empty[0];
    memset(name + 1, 0, 26);
    if ((unsigned char)(**line - '0') <= 9) {
        if (GPhoneJob_GetState(d->copsJob) != 3) {
            *status = 2;
            return;
        }
        if (GPhoneParse_UInt(line, status, &code, ',') != 0
            && GPhoneParse_UInt(line, status, &fmt, ',') != 0)
            GPhoneParse_QuotedString(line, status, name, 27, 0);
        if (*status == 1) {
            if (fmt == 0)
                StarRec_PAL_strncpy(d->oper.longName, name, 27);
            else if (fmt == 1)
                StarRec_PAL_strncpy(d->oper.shortName, name, 9);
            else if (fmt == 2)
                StarRec_PAL_strncpy(d->oper.mccMnc, name, 8);
            else
                StarRec_PAL_memset(&d->oper, 0, 52);
            d->oper.code = code;
        }
        GPhoneJob_Restart(d->copsJob);
        return;
    }
    if (GPhoneJob_GetState(d->job[idx]) != 3 || req->code != 36) {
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
