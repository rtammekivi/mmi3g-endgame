/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-optimize-sibling-calls */
struct GPhoneCbc {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int hold : 1;
    unsigned int : 29;
    unsigned char *flags;
    void *list;
    char job[32];
    unsigned int arg;
    unsigned int timeout;
    unsigned int period;
};

struct GPhoneCbcInfo {
    int valid;
    unsigned int bcs;
    unsigned int bcl;
    unsigned long level;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Restart(void *j) __asm__("FUN_081673c4");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneCbc_Parse(struct GPhoneCbc *c, char **line, int *status, struct GPhoneCbcInfo *info) __asm__("FUN_081a698c");

int GPhoneCbc_Parse(struct GPhoneCbc *c, char **line, int *status, struct GPhoneCbcInfo *info)
{
    void *job = c->job;
    char *start = *line;
    unsigned long lvl;
    int ret = 0;
    if (GPhoneJob_GetState(job) == 3)
        GPhoneJob_Restart(job);
    info->valid = 0;
    if (GPhoneParse_UInt(line, status, &info->bcs, ',') != 0) {
        GPhoneParse_UInt(line, status, &info->bcl, 0);
        if (!info->bcl)
            info->level = 0;
        else
            info->level = info->bcl / 20 + 1;
        if (*status == 1) {
            info->valid = 1;
            GPhoneFlags_SetBit(c->flags, 10, 1);
        }
    } else {
        ret = 1;
        *line = start;
    }
    return ret;
}

