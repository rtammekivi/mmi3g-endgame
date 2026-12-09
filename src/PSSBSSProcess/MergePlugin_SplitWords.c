/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080482bc");
char *StarRec_PAL_strchr(const char *s, int c) __asm__("FUN_080482bc");
unsigned int StarRec_PAL_strspn(const char *s, const char *t) __asm__("FUN_08046978");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");

extern const char *const mergeplugin_seps[] __asm__("d_0839f300");
extern const char s_space[] __asm__("s_082c6dc4");

unsigned char MergePlugin_SplitWords(const char *s, void *list) __asm__("FUN_080a8b48");

unsigned char MergePlugin_SplitWords(const char *s, void *list)
{
    char buf[64];
    char word[64];
    unsigned char ok = 1;
    int i;
    int len;
    unsigned int n;
    char *p;
    char *q;

    if (s == 0)
        ok = 0;
    else if (list == 0)
        ok = 0;
    else if (StarRec_PAL_strlen(s) > 64)
        ok = 0;
    else {
        StarRec_PAL_strcpy(buf, s);
        for (i = 0; i < 3; i++) {
            __asm__ volatile ("" : : "r" (q));
            p = buf;
            while ((q = StarRec_PAL_strstr(p, mergeplugin_seps[i])) != 0) {
                *q = ' ';
                p = q + 1;
            }
        }
        p = buf + StarRec_PAL_strspn(buf, s_space);
        len = StarRec_PAL_strlen(buf);
        while (StarRec_PAL_strlen(p) != 0) {
            q = StarRec_PAL_strchr(p, ' ');
            if (q != 0) {
                n = StarRec_PAL_strlen(p) - StarRec_PAL_strlen(q);
                if (n == 0) {
                    p++;
                } else {
                    StarRec_PAL_strncpy(word, p, n);
                    word[n] = 0;
                    p = q + 1;
                    if (GCFStrArray_Add(list, word) != 0) {
                        ok = 0;
                        p = buf + len;
                    }
                }
            } else {
                if (StarRec_PAL_strlen(p) != 0) {
                    n = StarRec_PAL_strlen(p);
                    StarRec_PAL_strncpy(word, p, n);
                    word[n] = 0;
                    if (GCFStrArray_Add(list, word) != 0)
                        ok = 0;
                    p = buf + len;
                } else
                    p = buf + len;
            }
        }
    }
    return ok;
}
