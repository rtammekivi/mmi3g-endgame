/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12M44_085dd8f4C1Ev=0x085f74f8 _ZN12M24_085dda04C1Ev=0x085f7474 _ZN12M60_085ddb4cC1Ev=0x085f72a0 _ZN12M36_085ddc54C1Ev=0x085f720c _ZN9NewBase12nwEj=0x0807e738 _ZN3M48C1EiPvi=0x085defd0 */

struct NewBase12 {
    void *operator new(unsigned size) throw();
};

struct M48 : NewBase12 {
    M48(int a, void *b, int c);
    char m_0[48];
};

struct Elem12A {
    int m_0;
    char m_4[4];
};

struct List12A {
    int m_count;
    const int &count() { return m_count; }
};

struct R12A {
    char m[8];
};

int eq12A(void *a, void *b) __asm__("FUN_0806d7e8");
R12A add12A(void *l, M48 *o) __asm__("FUN_08305dac");
void post12A(void *self, unsigned id, int *v) __asm__("FUN_085f80f8");

struct M44_085dd8f4 : NewBase12 {
    M44_085dd8f4();
    char m_0[44];
};

struct Sub085dd8f4 {
    char m_0[32];
    M44_085dd8f4 *m_slot;
    char m_pad[0];
    int m_36;
};

Elem12A *elem085dd8f4(List12A *l, int i) __asm__("FUN_085dd8bc");

class Dev085dd8f4 {
public:
    void f085dd8f4(void *key) __asm__("FUN_085dd8f4");
    char m_0[128];
    List12A m_list;
};

void Dev085dd8f4::f085dd8f4(void *key)
{
    int a, b;
    char *self = (char *)this;
    Sub085dd8f4 *sub = (Sub085dd8f4 *)(self + 252);
    M44_085dd8f4 *p = sub->m_slot;
    if (p == 0) {
        M44_085dd8f4 *o = new M44_085dd8f4();
        sub->m_slot = o;
    } else if (eq12A((char *)p + 20, key)) {
        (*(void (**)(void *, void *))(*(char **)self + 52))(self, sub->m_slot);
        return;
    }
    int i = 0;
    while (i < m_list.count()) {
        Elem12A *e = elem085dd8f4(&m_list, i);
        if (eq12A(e->m_4, key)) {
            Sub085dd8f4 *s2 = (Sub085dd8f4 *)(self + 188);
            if (s2->m_36 != -1) {
                M48 *o = new M48(s2->m_36, key, 3);
                add12A(self + 232, o);
                return;
            }
            a = 2;
            post12A(self, 0x80000003, &a);
            return;
        }
        i++;
    }
    b = 3;
    post12A(self, 0x80000003, &b);
}

struct M24_085dda04 : NewBase12 {
    M24_085dda04();
    char m_0[24];
};

struct Sub085dda04 {
    char m_0[28];
    M24_085dda04 *m_slot;
    char m_pad[4];
    int m_36;
};

Elem12A *elem085dda04(List12A *l, int i) __asm__("FUN_085dd8bc");

class Dev085dda04 {
public:
    void f085dda04(void *key) __asm__("FUN_085dda04");
    char m_0[128];
    List12A m_list;
};

void Dev085dda04::f085dda04(void *key)
{
    int a, b;
    char *self = (char *)this;
    Sub085dda04 *sub = (Sub085dda04 *)(self + 252);
    M24_085dda04 *p = sub->m_slot;
    if (p == 0) {
        M24_085dda04 *o = new M24_085dda04();
        sub->m_slot = o;
    } else if (eq12A((char *)p + 20, key)) {
        (*(void (**)(void *, void *))(*(char **)self + 48))(self, sub->m_slot);
        return;
    }
    int i = 0;
    while (i < m_list.count()) {
        Elem12A *e = elem085dda04(&m_list, i);
        if (eq12A(e->m_4, key)) {
            Sub085dda04 *s2 = (Sub085dda04 *)(self + 188);
            if (s2->m_36 != -1) {
                M48 *o = new M48(s2->m_36, key, 2);
                add12A(self + 232, o);
                return;
            }
            a = 2;
            post12A(self, 0x80000002, &a);
            return;
        }
        i++;
    }
    b = 3;
    post12A(self, 0x80000002, &b);
}

struct M60_085ddb4c : NewBase12 {
    M60_085ddb4c();
    char m_0[60];
};

struct Sub085ddb4c {
    char m_0[24];
    M60_085ddb4c *m_slot;
    char m_pad[8];
    int m_36;
};

Elem12A *elem085ddb4c(List12A *l, int i) __asm__("FUN_085ddb14");

class Dev085ddb4c {
public:
    void f085ddb4c(void *key) __asm__("FUN_085ddb4c");
    char m_0[108];
    List12A m_list;
};

void Dev085ddb4c::f085ddb4c(void *key)
{
    int a, b;
    char *self = (char *)this;
    Sub085ddb4c *sub = (Sub085ddb4c *)(self + 252);
    M60_085ddb4c *p = sub->m_slot;
    if (p == 0) {
        M60_085ddb4c *o = new M60_085ddb4c();
        sub->m_slot = o;
    } else if (eq12A((char *)p + 36, key)) {
        (*(void (**)(void *, void *))(*(char **)self + 44))(self, sub->m_slot);
        return;
    }
    int i = 0;
    while (i < m_list.count()) {
        Elem12A *e = elem085ddb4c(&m_list, i);
        if (eq12A(e->m_4, key)) {
            Sub085ddb4c *s2 = (Sub085ddb4c *)(self + 188);
            if (s2->m_36 != -1) {
                M48 *o = new M48(s2->m_36, key, 1);
                add12A(self + 232, o);
                return;
            }
            a = 2;
            post12A(self, 0x80000001, &a);
            return;
        }
        i++;
    }
    b = 3;
    post12A(self, 0x80000001, &b);
}

struct M36_085ddc54 : NewBase12 {
    M36_085ddc54();
    char m_0[36];
};

struct Sub085ddc54 {
    char m_0[20];
    M36_085ddc54 *m_slot;
    char m_pad[12];
    int m_36;
};

Elem12A *elem085ddc54(List12A *l, int i) __asm__("FUN_085ddb14");

class Dev085ddc54 {
public:
    void f085ddc54(void *key) __asm__("FUN_085ddc54");
    char m_0[108];
    List12A m_list;
};

void Dev085ddc54::f085ddc54(void *key)
{
    int a, b;
    char *self = (char *)this;
    Sub085ddc54 *sub = (Sub085ddc54 *)(self + 252);
    M36_085ddc54 *p = sub->m_slot;
    if (p == 0) {
        M36_085ddc54 *o = new M36_085ddc54();
        sub->m_slot = o;
    } else if (eq12A((char *)p + 32, key)) {
        (*(void (**)(void *, void *))(*(char **)self + 40))(self, sub->m_slot);
        return;
    }
    int i = 0;
    while (i < m_list.count()) {
        Elem12A *e = elem085ddc54(&m_list, i);
        if (eq12A(e->m_4, key)) {
            Sub085ddc54 *s2 = (Sub085ddc54 *)(self + 188);
            if (s2->m_36 != -1) {
                M48 *o = new M48(s2->m_36, key, 0);
                add12A(self + 232, o);
                return;
            }
            a = 2;
            post12A(self, 0x80000000, &a);
            return;
        }
        i++;
    }
    b = 3;
    post12A(self, 0x80000001, &b);
}
