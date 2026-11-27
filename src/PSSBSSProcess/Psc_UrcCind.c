/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x120];
    char ind[4];
};

extern const char s_empty[] __asm__("d_08357c2a+2");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
unsigned int GPhoneParse_SkipTo(char **p, int *status, unsigned int max, char c) __asm__("FUN_08163a2a");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int GPhoneIndTab_Upper(char *s) __asm__("FUN_081a19f4");
int GPhoneIndTab_SetName(void *t, const char *name, int n) __asm__("FUN_081a1bd8");
int GPhoneIndTab_FindByIndex(void *t, int idx, int *out) __asm__("FUN_081a1c14");
int GPhoneIndTab_SetValue(void *t, int n, int v) __asm__("FUN_081a1ac8");

void Psc_UrcCind(struct Psc *d, char **p, int *status) __asm__("FUN_08183cc4");

void Psc_UrcCind(struct Psc *d, char **p, int *status)
{
    int i = 1;
    char name[25];
    int val;
    int n;

    name[0] = s_empty[0];
    memset(name + 1, 0, 24);
    val = 0;
    if ((unsigned char)(**p - '0') <= 9) {
        do {
            GPhoneParse_UInt(p, status, &val, 0);
            if (*status != 1)
                break;
            GPhoneIndTab_FindByIndex(d->ind, i, &n);
            GPhoneIndTab_SetValue(d->ind, n, val);
            i++;
        } while (GPhoneParse_Char(p, status, ',') != 0);
    } else {
        do {
            while (GPhoneParse_Char(p, status, '(') != 0)
                ;
            if (**p == '"')
                GPhoneParse_QuotedString(p, status, name, 25, ',');
            else
                GPhoneParse_String(p, status, name, 25, ',');
            if (*status == 1) {
                GPhoneIndTab_Upper(name);
                GPhoneIndTab_SetName(d->ind, name, i);
            }
            GPhoneParse_SkipTo(p, status, 2, ')');
            i++;
        } while (GPhoneParse_Char(p, status, ',') != 0);
    }
}
