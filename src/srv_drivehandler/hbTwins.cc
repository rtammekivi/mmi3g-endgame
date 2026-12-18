/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9M0806e79cC1EPcii=0x0806eab8 */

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

int g0804ae44(int *, int *) __asm__("FUN_0804c9e0");
int *f0804ae44(int *a, int *b) __asm__("FUN_0804ae44");
int *f0804ae44(int *a, int *b)
{
    if (a != b) {
        g0804ae44(a, b);
        a[2] = b[2];
    }
    return a;
}

struct IntList0804cb1c {
    int m_count;
    int m_cap;
    int *m_data;
    int lastIndexOf(const int &v) const __asm__("FUN_0804cb1c");
};

int IntList0804cb1c::lastIndexOf(const int &v) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            i--;
        } while (i != -1 && v != m_data[i]);
    }
    return i;
}

struct IntList08052c48 {
    int m_count;
    int m_cap;
    int *m_data;
    int lastIndexOf(const int &v) const __asm__("FUN_08052c48");
};

int IntList08052c48::lastIndexOf(const int &v) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        do {
            i--;
        } while (i != -1 && v != m_data[i]);
    }
    return i;
}

struct M0806e79c {
    char m[60];
    static void *operator new(unsigned) throw() __asm__("FUN_080550a0");
    M0806e79c(char *b, int kind, int a);
};
M0806e79c *f0806e79c(int unused, char *ctx) __asm__("FUN_0806e79c");
M0806e79c *f0806e79c(int unused, char *ctx)
{
    return new M0806e79c(ctx + 8, 514, *(int *)ctx);
}

void *opnew08062b38(unsigned) __asm__("FUN_080550a0");
void ctor08062b38(void *, char *, int, int) __asm__("FUN_08063778");
void *f08062b38(char *, char *) __asm__("FUN_08062b38");
void *f08062b38(char *, char *a)
{
    void *p = opnew08062b38(708);
    if (p)
        ctor08062b38(p, a + 8, 514, *(int *)a);
    return p;
}
