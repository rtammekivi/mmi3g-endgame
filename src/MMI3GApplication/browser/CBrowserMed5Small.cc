/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char fileX[] __asm__("s_094ece74");
extern int *globalX __asm__("d_09a37738");

void f083b4260(void *p, void *self, int b) __asm__("FUN_083b4260");
void f083ad624(char *self, void *x, int a, int b) __asm__("FUN_083ad624");
void f083ad65c(void *self, int a, int b) __asm__("FUN_083ad65c");

void f083ad624(char *self, void *x, int a, int b)
{
    void *p = *(void **)(self + 124);
    if (p == 0)
        hbAssertFailed(2282, fileX);
    else
        f083b4260(p, x, b);
}

void f083ad65c(void *self, int a, int b)
{
    char *g = (char *)globalX;
    if (g)
        f083ad624(g, self, a, b);
}

void g083ad624(void *self, int a) __asm__("FUN_08393fbc");
void f08394898(char *self, const int *a) __asm__("FUN_08394898");
void f08394898(char *self, const int *a)
{
    *(int *)(self + 0xd8) = *a;
    g083ad624(self, 0xc000000d);
}

class CHBMutex {
public:
    void lock() __asm__("FUN_0806b8b0");
    void unlock() __asm__("FUN_0806b908");
    int m_[4];
};

struct Guard {
    CHBMutex *m_m;
    Guard(CHBMutex *m) : m_m(m) { m_m->lock(); }
    ~Guard() { m_m->unlock(); }
};

struct Item {
    char m_0[28];
    int m_28;
};

struct Table {
    char m_0[16];
    CHBMutex m_16;
    Item *find(int id) __asm__("FUN_083a8d6c");
    int f083aa268(const int *a) __asm__("FUN_083aa268");
};

int Table::f083aa268(const int *a)
{
    Guard g(&m_16);
    Item *it = find(*a);
    if (it)
        return it->m_28;
    return -1;
}

struct Item2 {
    char m_0[32];
    int m_32;
};

struct Table2 {
    char m_0[16];
    CHBMutex m_16;
    Item2 *find(int id) __asm__("FUN_083a8d6c");
    int f083aa218(const int *a) __asm__("FUN_083aa218");
};

int Table2::f083aa218(const int *a)
{
    Guard g(&m_16);
    Item2 *it = find(*a);
    if (it)
        return it->m_32;
    return -1;
}
