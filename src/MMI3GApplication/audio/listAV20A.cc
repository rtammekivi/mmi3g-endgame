/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct Ent {
    int m_k;
    int m_v;
};
struct L {
    int m_0;
    int m_4;
    char m_8[8];
    int m_16;
    char m_20[8];
    const int *const *m_28;
    char m_32[8];
    Ent *m_40;
};
int cmp(int a, const void *b) __asm__("FUN_0804b21c");
int count0907f2f4(L **self, const void *key) __asm__("FUN_0907f2f4");
int find0907f284(L **self, const void *key, int *pos) __asm__("FUN_0907f284");

int count0907f2f4(L **self, const void *key)
{
    L *l = *self;
    if (!l)
        return 0;
    int c = l->m_4;
    int n = 0;
    const int *const *p = l->m_28;
    for (int i = 0; i < c; i++)
        n += cmp(**p++, key) == 0;
    return n;
}

int find0907f284(L **self, const void *key, int *pos)
{
    L *l = *self;
    if (!l)
        return 0;
    int i = 0;
    int n = l->m_16;
    if (pos)
        i = *pos;
    Ent *e = l->m_40 + i;
    for (; i < n; i++, e++) {
        if (!cmp(e->m_k, key)) {
            if (pos)
                *pos = i + 1;
            return e->m_v;
        }
    }
    return 0;
}
