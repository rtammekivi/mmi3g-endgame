/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E8 {
    int m_a;
    int m_b;
};

struct L8 {
    int m_n;
    int m_cap;
    E8 *m_d;
};

int eq085de09c(const void *key, const E8 *e) __asm__("FUN_085f71e0");
int eq085de0ec(const void *key, const E8 *e) __asm__("FUN_085f7448");
int f085de09c(L8 *l, const void *key) __asm__("FUN_085de09c");
int f085de0ec(L8 *l, const void *key) __asm__("FUN_085de0ec");

int f085de09c(L8 *l, const void *key)
{
    int i = -1;
    if (l->m_n > 0) {
        i = l->m_n;
        for (;;) {
            i--;
            if (i == -1)
                break;
            if (eq085de09c(key, &l->m_d[i]))
                break;
        }
    }
    return i;
}

int f085de0ec(L8 *l, const void *key)
{
    int i = -1;
    if (l->m_n > 0) {
        i = l->m_n;
        for (;;) {
            i--;
            if (i == -1)
                break;
            if (eq085de0ec(key, &l->m_d[i]))
                break;
        }
    }
    return i;
}
