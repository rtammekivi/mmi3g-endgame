/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

int h08044640(char *) __asm__("FUN_08044108");
void g08044640(char *, int, int) __asm__("FUN_080445c8");
int f08044640(char *self) __asm__("FUN_08044640");
int f08044640(char *self)
{
    int r = h08044640(self);
    int ok = r != -1;
    if (ok)
        g08044640(self, r, r);
    return ok;
}

int h08054090(char *) __asm__("FUN_08053cf4");
void g08054090(char *, int, int) __asm__("FUN_08054018");
int f08054090(char *self) __asm__("FUN_08054090");
int f08054090(char *self)
{
    int r = h08054090(self);
    int ok = r != -1;
    if (ok)
        g08054090(self, r, r);
    return ok;
}

struct T12 {
    char d[12];
};
struct T8 {
    char d[8];
};

int f080590b8(int *l, const T12 *key) __asm__("FUN_080590b8");
void sc08059110(T8 *s) __asm__("FUN_08058df4");
void sd08059110(T8 *s) __asm__("FUN_08058ddc");
void kc08059110(T12 *k, int key, T8 *s) __asm__("FUN_08058e50");
void kd08059110(T12 *k) __asm__("FUN_08058e10");
int f08059110(int *l, int key) __asm__("FUN_08059110");

struct Tmp20 {
    T12 k;
    T8 s;
};

int f08059110(int *l, int key)
{
    Tmp20 t;
    sc08059110(&t.s);
    kc08059110(&t.k, key, &t.s);
    int r = f080590b8(l, &t.k);
    kd08059110(&t.k);
    sd08059110(&t.s);
    return r;
}

struct Elem8644 {
    int a, b, c;
};
struct CList8644 {
    int m_count;
    int m_cap;
    Elem8644 *m_data;
    int check(int a, int b, int c) __asm__("FUN_0805af50");
    void removeRange(int first, int last) __asm__("FUN_080724dc");
};
void CList8644::removeRange(int first, int last) {
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}
