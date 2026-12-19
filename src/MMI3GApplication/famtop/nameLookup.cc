/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct N {
    const char *name;
    int value;
};
int cmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
extern const N tb876c[] __asm__("d_099e876c");
extern const N tb881c[] __asm__("d_099e881c");
int f09229b30(const char *s, int which) __asm__("FUN_09229b30");
int f09229b30(const char *s, int which)
{
    const N *t = which ? tb881c : tb876c;
    unsigned n = which ? 11 : 22;
    if (s)
        for (unsigned i = 0; i < n; i++)
            if (!cmp(s, t[i].name))
                return t[i].value;
    return 0;
}
