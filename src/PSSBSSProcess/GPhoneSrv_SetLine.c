/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvCfg {
    char pad0[0x2c];
    unsigned int mode;
};

struct GPhoneSrvLine {
    int used;
    int id;
    char text[0xa1];
    char padA9[0xac - 0xa9];
    unsigned int type;
    char name[0xa1];
    char pad151[0x16c - 0x151];
};

struct GPhoneSrv {
    void *phone;
    struct GPhoneSrvCfg *cfg;
    char pad8[0x1bc4 - 0x8];
    int netType;
    char pad1bc8[0x3684 - 0x1bc8];
    struct GPhoneSrvLine lines[7];
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void GPhoneSrv_PrependChar(int c, char *s, unsigned int n) __asm__("FUN_0815aaf0");

int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");

int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name)
{
    unsigned int len;
    int ret = 0;
    unsigned int i = idx - 1;

    if (d == 0)
        return -9999;
    if (i > 6)
        ret = -201;
    else {
        if (number != 0) {
            len = StarRec_PAL_strlen(number);
            StarRec_PAL_strncpy(d->lines[i].text, number, 160);
            d->lines[i].text[160] = 0;
            if (number[0] == 0) {
                d->lines[i].text[0] = 0;
                type = 0;
            } else if (number[0] == '+' && number[1] == 0) {
                d->lines[i].text[0] = 0;
                type = 0;
            } else if ((type & 0xfe) == 0x90 && number[0] >= '0' && number[0] <= '9' && len > 5) {
                GPhoneSrv_PrependChar('+', d->lines[i].text, 0xa1);
            }
            if (d->cfg->mode < 2 && d->netType == 2 && type == 0x81
                && number[0] > '0' && number[0] <= '9' && len > 8) {
                GPhoneSrv_PrependChar('+', d->lines[i].text, 0xa1);
                type = 0x91;
            }
        }
        d->lines[i].type = type;
        if (name != 0) {
            StarRec_PAL_strncpy(d->lines[i].name, name, 160);
            d->lines[i].name[160] = 0;
        }
    }
    return ret;
}
