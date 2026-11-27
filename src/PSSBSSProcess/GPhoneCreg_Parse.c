/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 1;
    unsigned int urc : 1;
    unsigned int urcOn : 1;
    unsigned int : 26;
    unsigned char *flags;
};

struct GPhoneCregResult {
    int valid;
    unsigned int stat;
    unsigned int raw;
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneCreg_Parse(struct GPhoneCreg *c, char **line, int *status, struct GPhoneCregResult *r) __asm__("FUN_081a35a8");

int GPhoneCreg_Parse(struct GPhoneCreg *c, char **line, int *status, struct GPhoneCregResult *r)
{
    int ret = 0;

    r->valid = 0;
    if (GPhoneParse_UInt(line, status, &r->raw, ',') != 0) {
        if (r->raw == 0) {
            c->urcOn = 0;
        } else {
            c->urc = 1;
            c->urcOn = 1;
        }
        GPhoneParse_UInt(line, status, &r->raw, 0);
    }
    if (*status == 1) {
        if (r->raw > 5)
            r->raw = 4;
        r->valid = 1;
        r->stat = r->raw;
        GPhoneFlags_SetBit(c->flags, 21, 1);
    }
    return ret;
}
