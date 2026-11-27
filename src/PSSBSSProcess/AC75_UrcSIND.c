/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xde8];
    char indTab[4];
};

extern char s_08355cb0[] __asm__("s_08355cb0");
extern char s_08355cbc[] __asm__("s_08355cbc");

int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int GPhoneIndTab_SetValue(void *t, int n, int v) __asm__("FUN_081a1ac8");

void AC75_UrcSIND(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c304");

void AC75_UrcSIND(struct AC75 *d, char **line, int *status)
{
    char ind[40];
    int mode;
    int value;

    value = 0;
    mode = 0;
    GPhoneParse_String(line, status, ind, 40, ',');
    GPhoneParse_UInt(line, status, &mode, ',');
    GPhoneParse_UInt(line, status, &value, 0);
    if (*status != 1)
        return;
    if (StarRec_PAL_strncmp(ind, s_08355cb0, 9) == 0 && mode == 1)
        GPhoneIndTab_SetValue(d->indTab, 13, value);
    else if (StarRec_PAL_strncmp(ind, s_08355cbc, 8) == 0 && mode == 1)
        GPhoneIndTab_SetValue(d->indTab, 12, value);
}
