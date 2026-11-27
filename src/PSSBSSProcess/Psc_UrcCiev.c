/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x120];
    char ind[4];
};

extern const char s_empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneIndTab_Upper(char *s) __asm__("FUN_081a19f4");
int GPhoneIndTab_FindByName(void *t, const char *name, int *out) __asm__("FUN_081a1b78");
int GPhoneIndTab_FindByIndex(void *t, int idx, int *out) __asm__("FUN_081a1c14");
int GPhoneIndTab_SetValue(void *t, int n, int v) __asm__("FUN_081a1ac8");

void Psc_UrcCiev(struct Psc *d, char **p, int *status) __asm__("FUN_08183bcc");

void Psc_UrcCiev(struct Psc *d, char **p, int *status)
{
    char name[25];
    int idx;
    int n;
    int val;

    name[0] = s_empty[0];
    memset(name + 1, 0, 24);
    idx = 0;
    val = 0;
    if ((unsigned char)(**p - '0') <= 9) {
        GPhoneParse_UInt(p, status, &idx, ',');
        GPhoneIndTab_FindByIndex(d->ind, idx, &n);
    } else {
        if (**p == '"')
            GPhoneParse_QuotedString(p, status, name, 25, ',');
        else
            GPhoneParse_String(p, status, name, 25, ',');
        GPhoneIndTab_Upper(name);
        GPhoneIndTab_FindByName(d->ind, name, &n);
    }
    GPhoneParse_UInt(p, status, &val, 0);
    if (*status == 1)
        GPhoneIndTab_SetValue(d->ind, n, val);
}
