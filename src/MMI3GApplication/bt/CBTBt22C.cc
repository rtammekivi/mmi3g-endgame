/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct KeyList22C {
    int m_count;
};
int *keyAt22C(KeyList22C *l, int i) __asm__("FUN_080a0610");
int *valAt22C(void *l, int i) __asm__("FUN_084ab2ec");

int f0897f1f4(char *self, const int *key) __asm__("FUN_0897f1f4");
int f0897f1f4(char *self, const int *key)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int i = 0;
    while (i < ((KeyList22C *)base)->m_count) {
        if (*keyAt22C((KeyList22C *)base, i) == *key && *valAt22C(base + 112, i) == 1)
            return 1;
        i++;
    }
    return 0;
}

int *stAt22C(void *l, int i) __asm__("FUN_084ab284");

int f0897e83c(char *self) __asm__("FUN_0897e83c");
int f0897e83c(char *self)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int i = 0;
    while (i < ((KeyList22C *)base)->m_count) {
        if (*stAt22C(base + 16, i) != 0)
            return *keyAt22C((KeyList22C *)base, i);
        i++;
    }
    return 0;
}
