/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_name {
    int id;
    const char *str;
    int len;
};

extern struct dproto_name dproto_names[] __asm__("d_0839f758");

char *dproto_ToUpper(char *s, int n) __asm__("FUN_080af064");
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");

int dproto_Lookup(char *s, int n) __asm__("FUN_080af0b4");

int dproto_Lookup(char *s, int n)
{
    int i;

    if (n > 0)
        dproto_ToUpper(s, n);
    for (i = 0; dproto_names[i].id != -1; i++)
        if (dproto_MemCompare(s, n, dproto_names[i].str, dproto_names[i].len) == 0)
            return dproto_names[i].id;
    return -1;
}
