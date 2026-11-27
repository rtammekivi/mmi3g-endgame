/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCsq {
    unsigned int open : 1;
    unsigned int : 31;
    unsigned char *flags;
    void *list;
    char job[0x2c - 0x0c];
};

struct GPhoneCsqResult {
    int valid;
    unsigned int rssi;
    unsigned int ber;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Done(void *j) __asm__("FUN_081673c4");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneCsq_Parse(struct GPhoneCsq *c, char **line, int *status, struct GPhoneCsqResult *r) __asm__("FUN_081a3870");

int GPhoneCsq_Parse(struct GPhoneCsq *c, char **line, int *status, struct GPhoneCsqResult *r)
{
    int ret = 0;
    char *start = *line;

    if (GPhoneJob_GetState(c->job) == 3)
        GPhoneJob_Done(c->job);
    r->valid = 0;
    if (GPhoneParse_UInt(line, status, &r->rssi, ',') != 0) {
        GPhoneParse_UInt(line, status, &r->ber, 0);
        if (*status == 1) {
            r->valid = 1;
            GPhoneFlags_SetBit(c->flags, 22, 1);
        }
    } else {
        *line = start;
        ret = 1;
    }
    return ret;
}
