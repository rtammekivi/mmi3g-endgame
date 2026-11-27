/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char *GPhoneSs_Exclude[] __asm__("d_083b2c05+11019");

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

int GPhoneSs_IsCode(const char *s) __asm__("FUN_081a511c");
int GPhoneSs_IsDial(const char *s) __asm__("FUN_081a5198");

int GPhoneSs_IsCode(const char *s)
{
    const char *hash = 0;
    int ret = 0;
    if (s != 0) {
        while (*s == ' ')
            s++;
        if (*s == '*' || *s == '#') {
            s++;
            if (*s == '*' || *s == '#')
                s++;
            for (; *s != 0; s++)
                if (*s == '#')
                    hash = s;
            if (hash != 0)
                s = hash;
            if (*s != 0) {
                s++;
                while (*s == ' ')
                    s++;
                if (*s == 0)
                    ret = 1;
            }
        }
    }
    return ret;
}

int GPhoneSs_IsDial(const char *s)
{
    const char **t = GPhoneSs_Exclude;
    int ret = 1;
    if (GPhoneSs_IsCode(s) == 0)
        ret = 0;
    else
        for (; *t != 0; t++)
            if (StarRec_PAL_strncmp(s, *t, StarRec_PAL_strlen(*t)) == 0) {
                ret = 0;
                break;
            }
    return ret;
}
