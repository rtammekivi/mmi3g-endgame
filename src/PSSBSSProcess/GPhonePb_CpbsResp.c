/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneJob {
    char pad0[0x8];
    const char *cmd;
    char pad0c[0x20 - 0x0c];
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int noJob : 1;
    unsigned int error : 1;
    unsigned int : 1;
    unsigned int valid : 1;
    unsigned int : 27;
    char pad04[0x0c - 0x04];
    void *ctx;
    void *srv;
    struct GPhoneJob job;
    int timeout;
    int retry;
    void *arg;
    char pad40[0x108 - 0x40];
    int storage;
    int used;
    int total;
    char pad114[0x124 - 0x114];
    int wantMask;
    unsigned short mask;
};

extern const char s_ATCPBS_Q[] __asm__("s_0835a870");

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneParse_SkipSpaces(char **p, int *status) __asm__("FUN_08163984");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhonePb_StorageId(const char *name, int *storage) __asm__("FUN_081a3d78");
int GPhonePb_Done(struct GPhonePb *p) __asm__("FUN_081a39e0");

int GPhonePb_CpbsResp(struct GPhonePb *p, char **line, int *status) __asm__("FUN_081a3e64");

int GPhonePb_CpbsResp(struct GPhonePb *p, char **line, int *status)
{
    unsigned short mask = 0;
    char name[12];
    int id;
    int ret = GPhoneSrv_GetSignal(p->srv);
    if (GPhoneJob_GetState(&p->job) != 3)
        p->noJob = 1;
    else if (StarRec_PAL_strstr(p->job.cmd, s_ATCPBS_Q) != 0) {
        GPhoneParse_Char(line, status, '(');
        while (**line == '"' && *status == 1) {
            GPhoneParse_QuotedString(line, status, name, 10, ',');
            if (GPhonePb_StorageId(name, &id) == 0)
                mask |= 1 << id;
        }
        if (!(mask & 1))
            ret = 5;
        if (p->wantMask)
            p->mask = mask;
        goto done;
    } else {
        int r;
        if (GPhoneParse_Char(line, status, '(') == 0) {
            if (**line == '"')
                r = GPhoneParse_QuotedString(line, status, name, 10, ',');
            else
                r = GPhoneParse_String(line, status, name, 10, ',');
            if (r != 0) {
                GPhoneParse_SkipSpaces(line, status);
                GPhoneParse_UInt(line, status, &p->used, ',');
                GPhoneParse_SkipSpaces(line, status);
                GPhoneParse_UInt(line, status, &p->total, 0);
            } else {
                p->used = 0;
                p->total = 0;
            }
            if (GPhonePb_StorageId(name, &p->storage) != 0)
                p->storage = 12;
            if (*status == 1) {
                p->valid = 1;
                if (p->storage == 0)
                    ret = 3;
                goto done;
            }
        }
        p->error = 1;
    }
    p->storage = 12;
done:
    GPhonePb_Done(p);
    return ret;
}
