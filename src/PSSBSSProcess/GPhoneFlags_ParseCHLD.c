/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char s_1X[] __asm__("d_08355208");
extern const char s_1x[] __asm__("d_08355208+4");
extern const char s_2X[] __asm__("d_08355208+8");
extern const char s_2x[] __asm__("d_08355208+12");

int GPhoneParse_SkipSpaces(char **p, int *status) __asm__("FUN_08163984");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_SetBit(unsigned char *f, int n, int v) __asm__("FUN_081674ac");

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status) __asm__("FUN_081675a4");

void GPhoneFlags_ParseCHLD(unsigned char *f, char **p, int *status)
{
    unsigned int lo = 0;
    unsigned int hi = 0;
    unsigned int i;

    if (GPhoneParse_Char(p, status, '(') != 0) do {
        GPhoneParse_SkipSpaces(p, status);
        if (GPhoneParse_Literal(p, status, s_1X) != 0 || GPhoneParse_Literal(p, status, s_1x) != 0)
            GPhoneFlags_SetBit(f, 17, 1);
        else if (GPhoneParse_Literal(p, status, s_2X) != 0 || GPhoneParse_Literal(p, status, s_2x) != 0)
            GPhoneFlags_SetBit(f, 18, 1);
        else {
            GPhoneParse_UInt(p, status, (int *)&lo, 0);
            GPhoneParse_SkipSpaces(p, status);
            if (lo <= 4)
                GPhoneFlags_SetBit(f, lo + 12, 1);
            if (GPhoneParse_Char(p, status, '-') != 0) {
                GPhoneParse_SkipSpaces(p, status);
                GPhoneParse_UInt(p, status, (int *)&hi, 0);
                GPhoneParse_SkipSpaces(p, status);
                if (lo < hi && hi <= 4)
                    for (i = lo + 1; i <= hi; i++)
                        GPhoneFlags_SetBit(f, i + 12, 1);
            }
        }
    } while (GPhoneParse_Char(p, status, ',') != 0);
}
