/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct El12J {
    char m_0[8];
    unsigned long long m_8;
    char m_16[4];
    char m_20[12];
};

struct Ls12J {
    int m_count;
    El12J *at(int i) __asm__("FUN_08777728");
    const int &count() { return m_count; }
};

int copy12J(void *dst, const void *src) __asm__("FUN_080641d0");
void f0879da00(void *self, Ls12J *l, const unsigned *key, void *dst) __asm__("FUN_0879da00");

void f0879da00(void *self, Ls12J *l, const unsigned *key, void *dst)
{
    for (int i = 0; i < l->m_count; i++) {
        if (l->at(i)->m_8 == *key)
            copy12J(dst, l->at(i)->m_20);
    }
}
