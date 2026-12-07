/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct L28 {
    int m_count;
    const int &count() const { return m_count; }
};
struct S9ee4 {
    char m_pad[28];
    L28 m_list;
};
char *at9ee4(L28 *l, int i) __asm__("FUN_08429eac");
char *id9ee4(char *p) __asm__("FUN_08429828");
char *f08429ee4(S9ee4 *self, const char *k) __asm__("FUN_08429ee4");
char *f08429ee4(S9ee4 *self, const char *k)
{
    char *found = 0;
    for (int i = 0; i < self->m_list.count() && !found; i++) {
        char c = *id9ee4(at9ee4(&self->m_list, i));
        if (*k == c)
            found = at9ee4(&self->m_list, i);
    }
    return found;
}

struct Rec {
    char m_pad[4];
    char m_4;
    char m_5;
};
struct S9dcc {
    char m_pad[68];
    L28 m_list;
};
Rec **at9dcc(L28 *l, int i) __asm__("FUN_0805f3e4");
Rec *f08429dcc(S9dcc *self, const char *a, const char *b) __asm__("FUN_08429dcc");
Rec *f08429dcc(S9dcc *self, const char *a, const char *b)
{
    Rec *found = 0;
    for (int i = 0; i < self->m_list.count() && !found; i++) {
        char c4 = (*at9dcc(&self->m_list, i))->m_4;
        if (*a == c4) {
            char c5 = (*at9dcc(&self->m_list, i))->m_5;
            if (*b == c5)
                found = *at9dcc(&self->m_list, i);
        }
    }
    return found;
}
