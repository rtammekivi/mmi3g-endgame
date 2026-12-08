/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct E12 {
    int m_0;
    int m_4;
    int m_8;
};

struct Key {
    long long m_id;
};

struct Ent {
    int m_0;
    long long m_id;
};

struct L087afa60 {
    int m_count;
};

Ent *at087afa60(void *l, int i) __asm__("FUN_087afa28");
int f087afa60(char *a, const Key *k) __asm__("FUN_087afa60");

int f087afa60(char *a, const Key *k)
{
    char *l = a + 68;
    for (int i = 0; i < ((L087afa60 *)l)->m_count; i++) {
        Ent *e = at087afa60(l, i);
        if (e->m_id == k->m_id)
            return at087afa60(l, i)->m_0;
    }
    return 0;
}
