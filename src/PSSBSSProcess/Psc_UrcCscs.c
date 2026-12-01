/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc;

extern const char empty[] __asm__("d_08357c2a+2");
extern const char s_ucs2[] __asm__("s_08357c48");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

void Psc_UrcCscs(struct Psc *d, char **p, int *status) __asm__("FUN_081854ac");

void Psc_UrcCscs(struct Psc *d, char **p, int *status)
{
    char cs[10];
    int more;

    cs[0] = empty[0];
    memset(&cs[1], 0, 9);
    if (GPhoneParse_Char(p, status, '(') != 0) {
        do {
            more = GPhoneParse_QuotedString(p, status, cs, 10, ',');
            if (StarRec_PAL_strcmp(s_ucs2, cs) == 0)
                return;
        } while (more == 1);
    } else {
        register char sep __asm__ ("r1") = 0;
        GPhoneParse_QuotedString(p, status, cs, 10, sep);
    }
}
