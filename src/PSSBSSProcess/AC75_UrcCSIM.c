/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75Csim {
    int busy;
    int f4;
    int f8;
    int fc;
    char f10;
};

struct AC75 {
    char pad0[0x163c];
    struct AC75Csim csim;
};

extern char s_08355cc8[] __asm__("s_08355cc8");
extern char s_08355cd0[] __asm__("d_08355ccd+3");

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

void AC75_UrcCSIM(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c3c0");

void AC75_UrcCSIM(struct AC75 *d, char **line, int *status)
{
    char resp[30];
    int len = 0;

    GPhoneParse_UInt(line, status, &len, ',');
    GPhoneParse_QuotedString(line, status, resp, 30, 0);
    if (*status != 1)
        return;
    if (StarRec_PAL_strncmp(resp, s_08355cc8, 4) == 0) {
        d->csim.f4 = 0;
        d->csim.fc = 0;
        d->csim.f10 = 0;
        return;
    }
    if (len == 4 && StarRec_PAL_strncmp(resp, s_08355cd0, 3) == 0) {
        d->csim.f4 = 1;
        d->csim.f8 = 0;
        switch (resp[3]) {
        default:
            d->csim.fc = 5;
            break;
        case 'C':
            d->csim.fc = 4;
            break;
        case '9':
            d->csim.fc = 3;
            break;
        case '6':
            d->csim.fc = 2;
            break;
        case '3':
            d->csim.fc = 1;
            break;
        }
    } else
        *status = 2;
}
