/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneMatch {
    const char *name;
    int val;
};

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");

int GPhoneParse_Table(char **p, const struct GPhoneMatch *tab, int *out) __asm__("FUN_081680a8");
int GPhoneTable_Lookup(int key, const struct GPhoneMatch *tab) __asm__("FUN_08168110");

int GPhoneParse_Table(char **p, const struct GPhoneMatch *tab, int *out)
{
    int status = 1;
    int i;

    *out = 0;
    for (i = 0; tab[i].name != 0 && tab[i].val != 0; i++) {
        if (GPhoneParse_Literal(p, &status, tab[i].name) != 0) {
            *out = tab[i].val;
            break;
        }
    }
    return *out == 0 ? -1 : 0;
}

int GPhoneTable_Lookup(int key, const struct GPhoneMatch *tab)
{
    int ret = 0;
    int i;

    for (i = 0; tab[i].name != 0 && tab[i].val != 0; i++) {
        if ((int)tab[i].name == key) {
            ret = tab[i].val;
            break;
        }
    }
    return ret;
}
