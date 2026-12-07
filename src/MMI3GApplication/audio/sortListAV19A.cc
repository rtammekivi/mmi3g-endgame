/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct KAV19A { unsigned short m_k; char m_pad[6]; };
struct KAV19B { unsigned short m_k; char m_pad[10]; };

char *at0843813c(char *, int) __asm__("FUN_0843813c");
int cmp08438ea0(char *, char *, KAV19A *) __asm__("FUN_08438ea0");
int lbf08438f44(char *, KAV19A *) __asm__("FUN_08438f44");
int find08438f98(char *, KAV19A *) __asm__("FUN_08438f98");
void kc08437e2c(KAV19A *, int, int *) __asm__("FUN_08437e2c");
void kd08437e42(KAV19A *) __asm__("FUN_08437e42");
int f08438ff0(char *, int) __asm__("FUN_08438ff0");

int find08438f98(char *self, KAV19A *key)
{
    int i = lbf08438f44(self, key);
    if (i >= *(int *)self || cmp08438ea0(self + 24, at0843813c(self, i), key))
        i = -1;
    return i;
}

int f08438ff0(char *self, int key)
{
    int z = 0;
    KAV19A t;
    kc08437e2c(&t, key, &z);
    int r = find08438f98(self, &t);
    kd08437e42(&t);
    return r;
}

int cmp08438ea0(char *, char *a, KAV19A *b)
{
    if (*(unsigned short *)a > b->m_k)
        return -1;
    return b->m_k > *(unsigned short *)a;
}

char *at084383b8(char *, int) __asm__("FUN_084383b8");
int cmp084396a0(char *, char *, KAV19B *) __asm__("FUN_084396a0");
int lbf0843972c(char *, KAV19B *) __asm__("FUN_0843972c");
int find08439780(char *, KAV19B *) __asm__("FUN_08439780");
void kc08438504(KAV19B *, int, int *) __asm__("FUN_08438504");
void kd08437e50(KAV19B *) __asm__("FUN_08437e50");
int f084397d8(char *, int) __asm__("FUN_084397d8");

int find08439780(char *self, KAV19B *key)
{
    int i = lbf0843972c(self, key);
    if (i >= *(int *)self || cmp084396a0(self + 28, at084383b8(self, i), key))
        i = -1;
    return i;
}

int f084397d8(char *self, int key)
{
    int z = 0;
    KAV19B t;
    kc08438504(&t, key, &z);
    int r = find08439780(self, &t);
    kd08437e50(&t);
    return r;
}

char *at08438188(char *, int) __asm__("FUN_08438188");
int cmp08439888(char *, char *, KAV19A *) __asm__("FUN_08439888");
int lbf08439910(char *, KAV19A *) __asm__("FUN_08439910");
int find08439964(char *, KAV19A *) __asm__("FUN_08439964");
void kc0843857c(KAV19A *, int, int *) __asm__("FUN_0843857c");
void kd08437e68(KAV19A *) __asm__("FUN_08437e68");
int f084399bc(char *, int) __asm__("FUN_084399bc");

int find08439964(char *self, KAV19A *key)
{
    int i = lbf08439910(self, key);
    if (i >= *(int *)self || cmp08439888(self + 24, at08438188(self, i), key))
        i = -1;
    return i;
}

int f084399bc(char *self, int key)
{
    int z = 0;
    KAV19A t;
    kc0843857c(&t, key, &z);
    int r = find08439964(self, &t);
    kd08437e68(&t);
    return r;
}

char *at0843f8f8(char *, int) __asm__("FUN_0843f8f8");
int cmp0843fb44(char *, char *, KAV19A *) __asm__("FUN_0843fb44");
int lbf0843fc74(char *, KAV19A *) __asm__("FUN_0843fc74");
int find0843fcc8(char *, KAV19A *) __asm__("FUN_0843fcc8");
void kc0843f64c(KAV19A *, int, int *) __asm__("FUN_0843f64c");
void kd0843f662(KAV19A *) __asm__("FUN_0843f662");
int f0843fd20(char *, int) __asm__("FUN_0843fd20");

int find0843fcc8(char *self, KAV19A *key)
{
    int i = lbf0843fc74(self, key);
    if (i >= *(int *)self || cmp0843fb44(self + 24, at0843f8f8(self, i), key))
        i = -1;
    return i;
}

int f0843fd20(char *self, int key)
{
    int z = 0;
    KAV19A t;
    kc0843f64c(&t, key, &z);
    int r = find0843fcc8(self, &t);
    kd0843f662(&t);
    return r;
}

char *at0843f944(char *, int) __asm__("FUN_0843f944");
int cmp0843fbd4(char *, char *, KAV19A *) __asm__("FUN_0843fbd4");
int lbf0843fd74(char *, KAV19A *) __asm__("FUN_0843fd74");
int find0843fdc8(char *, KAV19A *) __asm__("FUN_0843fdc8");
void kc0843f670(KAV19A *, int, int *) __asm__("FUN_0843f670");
void kd0843f686(KAV19A *) __asm__("FUN_0843f686");
int f0843fe20(char *, int) __asm__("FUN_0843fe20");

int find0843fdc8(char *self, KAV19A *key)
{
    int i = lbf0843fd74(self, key);
    if (i >= *(int *)self || cmp0843fbd4(self + 24, at0843f944(self, i), key))
        i = -1;
    return i;
}

int f0843fe20(char *self, int key)
{
    int z = 0;
    KAV19A t;
    kc0843f670(&t, key, &z);
    int r = find0843fdc8(self, &t);
    kd0843f686(&t);
    return r;
}
