/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN3LogC1EPv=0x08079758 _ZN3LogD1Ev=0x0807970c _ZN9L0842b944C1Ev=0x08429bd8 _ZN9L0842b944D1Ev=0x0805f374 _ZN9L08434394C1Ev=0x084331c0 _ZN9L08434394D1Ev=0x08431658 _ZN9L08434394aSERK9R08434394=0x08434320 _ZN9R08434394D1Ev=0x0807d524 _ZN9T0842adccC1Ev=0x084297b0 _ZN9T0842adccD1Ev=0x084297ce _ZN9L08434470C1Ev=0x084331c0 _ZN9L08434470D1Ev=0x08431658 _ZN9L08434470aSERK9R08434470=0x08434320 _ZN9R08434470D1Ev=0x0807d524 */

extern char d_09cdbef0[] __asm__("d_09cdbef0");
struct Log {
    void *l;
    Log(void *ctx);
    ~Log();
    void printf(const char *fmt, ...) __asm__("FUN_08079ddc");
    void print(const char *fmt, ...) __asm__("FUN_08079c54");
    void warn(const char *fmt, ...) __asm__("FUN_08079d18");
};
struct E0842a3a0 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
};
struct L0842a3a0 {
    int m_count;
    E0842a3a0 **at(int i) __asm__("FUN_0805f3e4");
};
static inline int match0842a3a0(const unsigned char &x, const unsigned char &w)
{
    return x == w || w == 0xff;
}
void apply0842a3a0(E0842a3a0 *e, int v) __asm__("FUN_08435a4c");
void notify0842a3a0(char *self) __asm__("FUN_0842a2d8");
int f0842a3a0(char *self, int v, const unsigned char &a, const unsigned char &b) __asm__("FUN_0842a3a0");
int f0842a3a0(char *self, int v, const unsigned char &a, const unsigned char &b)
{
    int ret = 0;
    Log log(d_09cdbef0);
    L0842a3a0 &l = *(L0842a3a0 *)(self + 68);
    for (int i = 0; i < l.m_count; i++) {
        if (match0842a3a0((*l.at(i))->m_4, a) && match0842a3a0((*l.at(i))->m_5, b)) {
            ret = 1;
            apply0842a3a0(*l.at(i), v);
        }
    }
    notify0842a3a0(self);
    return ret;
}

extern const char d_095123d0[] __asm__("d_095123d0");
struct E0842b944;
struct L0842b944 {
    int m_count;
    int m_pad[3];
    L0842b944();
    ~L0842b944();
    E0842b944 **at(int i) __asm__("FUN_0805f3e4");
};
class V0842b944 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void request(const unsigned char &a, const unsigned char &b, const int &n);
};
void collect0842b944(char *self, const unsigned char &a, const unsigned char &b, L0842b944 *out) __asm__("FUN_0842af60");
void apply0842b944(E0842b944 *e, int v) __asm__("FUN_08434618");
void f0842b944(char *self, const unsigned char &a, const unsigned char &b, int v) __asm__("FUN_0842b944");
void f0842b944(char *self, const unsigned char &a, const unsigned char &b, int v)
{
    Log log(d_09cdbef0);
    if (a && b) {
        L0842b944 list;
        collect0842b944(self, a, b, &list);
        for (int i = 0; i < list.m_count; i++)
            apply0842b944(*list.at(i), v);
    } else {
        log.print(d_095123d0);
        (*(V0842b944 **)(self + 16))->request(a, b, 1);
    }
}

extern char d_09cdbfb4[] __asm__("d_09cdbfb4");
extern const char d_0951757c[] __asm__("d_0951757c");
extern int d_095d00b0 __asm__("d_095d00b0");
struct E08435fc0 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
};
struct S08435fc0 {
    int m_0;
    E08435fc0 *m_4;
    char m_8[16];
    int m_24;
};
void prep08435fc0(E08435fc0 *e) __asm__("FUN_08433cc4");
int request08435fc0(S08435fc0 *self, const unsigned char &a, const unsigned char &b, const int &c, const char &d, int e, int f) __asm__("FUN_08435b44");
void fail08435fc0(E08435fc0 *e, const int &status) __asm__("FUN_08433b6c");
int finish08435fc0(S08435fc0 *self, int n) __asm__("FUN_08435e8c");
int f08435fc0(S08435fc0 *self, E08435fc0 *e) __asm__("FUN_08435fc0");
int f08435fc0(S08435fc0 *self, E08435fc0 *e)
{
    int ret = 0;
    Log log(d_09cdbfb4);
    if (e && self->m_24) {
        log.printf(d_0951757c, e->m_4, e->m_5);
        self->m_4 = e;
        prep08435fc0(e);
        int status = 5;
        if (d_095d00b0 || (status = request08435fc0(self, self->m_4->m_4, self->m_4->m_5, 0, (char)-1, 1, 0)) == 0)
            ret = finish08435fc0(self, 1);
        else
            fail08435fc0(e, status);
    }
    return ret;
}

extern char d_09cdbf9c[] __asm__("d_09cdbf9c");
extern const char d_095169d8[] __asm__("d_095169d8");
struct R08434394 {
    ~R08434394();
    char m[24];
};
struct E08434394 {
    int m_0;
    int m_4;
};
struct L08434394 {
    int m_count;
    char m_pad[20];
    L08434394();
    ~L08434394();
    L08434394 &operator=(const R08434394 &o);
    E08434394 *at(int i) __asm__("FUN_0843184c");
};
struct S08434394 {
    void *m_0;
    unsigned char m_4;
    unsigned char m_5;
};
R08434394 query08434394(void *h, unsigned char a, unsigned char b, const int &n) __asm__("FUN_0842e4f0");
int f08434394(S08434394 *s) __asm__("FUN_08434394");
int f08434394(S08434394 *s)
{
    int found = 0;
    Log log(d_09cdbf9c);
    if (s->m_0) {
        L08434394 list;
        list = query08434394(s->m_0, s->m_4, s->m_5, 8);
        for (int i = 0; !found && i < list.m_count; i++) {
            if (list.at(i)->m_4 == 1)
                found = 1;
        }
    } else {
        log.print(d_095169d8);
    }
    return found;
}

extern const char d_09517a58[] __asm__("d_09517a58");
extern const char d_09517aa4[] __asm__("d_09517aa4");
struct E0843657c {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
};
struct S0843657c {
    int m_0;
    E0843657c *m_4;
    char m_8[16];
    void *m_24;
};
void stop0843657c(S0843657c *self) __asm__("FUN_084364f4");
int notify0843657c(void *h, const unsigned char &b, int x, int y) __asm__("FUN_08431b70");
void clear0843657c(E0843657c *e) __asm__("FUN_08433c24");
int request0843657c(void *h, const unsigned char &a, const unsigned char &b, const int &c, const char &d, int e, int f) __asm__("FUN_08432fc8");
void f0843657c(S0843657c *self, int flag) __asm__("FUN_0843657c");
void f0843657c(S0843657c *self, int flag)
{
    Log log(d_09cdbfb4);
    if (self->m_4) {
        log.printf(d_09517a58, self->m_4->m_4, flag);
        stop0843657c(self);
        if (flag && !d_095d00b0 && self->m_24)
            notify0843657c(self->m_24, self->m_4->m_5, 0, 1);
        clear0843657c(self->m_4);
        if (!d_095d00b0 && self->m_24) {
            if (request0843657c(self->m_24, self->m_4->m_4, self->m_4->m_5, 0, (char)-1, 0, 1))
                log.print(d_09517aa4);
        }
        self->m_4 = 0;
    }
}

struct E08436a20;
struct E08436a20 {
    int m_0;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
};
struct L08436a20 {
    int m_count;
    int indexOf(const E08436a20 *const &e) __asm__("FUN_0807be4c");
    void remove(const E08436a20 *const &e) __asm__("FUN_0807bf28");
    E08436a20 **at(int i) __asm__("FUN_0805f3e4");
    void insert(int pos, E08436a20 *e) __asm__("FUN_08436868");
};
void added08436a20(E08436a20 *e) __asm__("FUN_08433d64");
struct S08436a20 {
    int m_0;
    int m_4;
    L08436a20 m_8;
};
void f08436a20(S08436a20 *self, E08436a20 *e) __asm__("FUN_08436a20");
void f08436a20(S08436a20 *self, E08436a20 *e)
{
    Log log(d_09cdbfb4);
    if (e) {
        unsigned prio = e->m_6;
        if (self->m_8.indexOf(e) != -1)
            self->m_8.remove(e);
        int pos = 0;
        int done = 0;
        int i = 0;
        while (i < self->m_8.m_count) {
            E08436a20 *x = *self->m_8.at(i);
            if (x) {
                done = x->m_6 >= prio;
                if (done)
                    pos = i;
            }
            i++;
            if (i >= self->m_8.m_count)
                break;
            if (done)
                break;
        }
        self->m_8.insert(pos, e);
        added08436a20(e);
    }
}

extern char d_09cdbed8[] __asm__("d_09cdbed8");
extern const char d_09511ea0[] __asm__("d_09511ea0");
extern const char d_09511ed8[] __asm__("d_09511ed8");
extern const char d_09511f28[] __asm__("d_09511f28");
struct T0842adcc {
    T0842adcc();
    ~T0842adcc();
    char m[8];
};
unsigned get0842adcc(char *x) __asm__("FUN_08429848");
int set0842adcc(char *x, unsigned m) __asm__("FUN_08431264");
int find0842adcc(char *x, unsigned char i, T0842adcc *t) __asm__("FUN_08431558");
void found0842adcc(char *self, unsigned char i, T0842adcc *t) __asm__("FUN_0842acf4");
void f0842adcc(char *self, const unsigned *bits) __asm__("FUN_0842adcc");
void f0842adcc(char *self, const unsigned *bits)
{
    Log log(d_09cdbed8);
    log.printf(d_09511ea0, *bits);
    unsigned m = *bits;
    if (m) {
        char *x = self + 84;
        unsigned old = get0842adcc(x);
        set0842adcc(x, m);
        unsigned bit = 1;
        for (unsigned char i = 0; i < 32; i++, bit <<= 1) {
            if (old & m & bit) {
                T0842adcc t;
                if (find0842adcc(x, i, &t))
                    found0842adcc(self, i, &t);
                else
                    log.print(d_09511ed8, i);
            }
        }
    } else {
        log.printf(d_09511f28, m);
    }
}

extern const char d_0951262c[] __asm__("d_0951262c");
extern const char d_09512680[] __asm__("d_09512680");
class A0842bd88 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void enable(int on);
};
class B0842bd88 {
public:
    virtual void w0();
    virtual void w1();
    virtual void w2();
    virtual void w3();
    virtual void w4();
    virtual void w5();
    virtual void result(const int &a, const int &b);
};
struct S0842bd88 {
    char m_0[16];
    A0842bd88 *m_16;
    B0842bd88 *m_20;
};
int check0842bd88(S0842bd88 *self, int arg) __asm__("FUN_0842a0f4");
void prep0842bd88(S0842bd88 *self) __asm__("FUN_0842b0b8");
void stop0842bd88(S0842bd88 *self) __asm__("FUN_0842bcf0");
void apply0842bd88(S0842bd88 *self, int arg) __asm__("FUN_0842aa1c");
void f0842bd88(S0842bd88 *self, int arg) __asm__("FUN_0842bd88");
void f0842bd88(S0842bd88 *self, int arg)
{
    Log log(d_09cdbef0);
    if (check0842bd88(self, arg)) {
        prep0842bd88(self);
        if (self->m_16)
            self->m_16->enable(0);
        else
            log.print(d_0951262c);
        stop0842bd88(self);
        apply0842bd88(self, arg);
        if (self->m_16) {
            self->m_16->enable(1);
            self->m_20->result(0, 0);
        } else {
            log.print(d_0951262c);
        }
    } else {
        log.warn(d_09512680);
        self->m_20->result(0, 7);
    }
}

struct R08434470 {
    ~R08434470();
    char m[24];
};
struct E08434470 {
    unsigned char m_0;
    int m_4;
};
struct L08434470 {
    int m_count;
    char m_pad[20];
    L08434470();
    ~L08434470();
    L08434470 &operator=(const R08434470 &o);
    E08434470 *at(int i) __asm__("FUN_0843184c");
};
struct S08434470 {
    void *m_0;
    unsigned char m_4;
    unsigned char m_5;
};
R08434470 query08434470(void *h, unsigned char a, unsigned char b, const int &n) __asm__("FUN_0842e4f0");
int f08434470(S08434470 *s, unsigned char key) __asm__("FUN_08434470");
int f08434470(S08434470 *s, unsigned char key)
{
    int found = 0;
    Log log(d_09cdbf9c);
    if (s->m_0) {
        L08434470 list;
        list = query08434470(s->m_0, s->m_4, s->m_5, 8);
        for (int i = 0; !found && i < list.m_count; i++) {
            if (list.at(i)->m_0 == key && list.at(i)->m_4 == 1)
                found = 1;
        }
    } else {
        log.print(d_095169d8);
    }
    return found;
}

struct A0843f3ac {
    void attach(char *owner) __asm__("FUN_08186e9c");
    unsigned short id() __asm__("FUN_08186e88");
};
struct M0843f3ac {
    int find(const unsigned short &k) __asm__("FUN_081abe88");
    int remove(const unsigned short &k) __asm__("FUN_081abf60");
    void insert(const unsigned short &k, A0843f3ac *const &v) __asm__("FUN_081ac20c");
};
void f0843f3ac(char *self) __asm__("FUN_0843f3ac");
void f0843f3ac(char *self)
{
    ((A0843f3ac *)(self + 92))->attach(self);
    ((A0843f3ac *)(self + 572))->attach(self);
    ((A0843f3ac *)(self + 1196))->attach(self);
    unsigned short key = 0;
    key = ((A0843f3ac *)(self + 92))->id();
    if (((M0843f3ac *)(self + 32))->find(key) != -1)
        ((M0843f3ac *)(self + 32))->remove(key);
    ((M0843f3ac *)(self + 32))->insert(key, (A0843f3ac *)(self + 92));
    key = ((A0843f3ac *)(self + 572))->id();
    if (((M0843f3ac *)(self + 32))->find(key) != -1)
        ((M0843f3ac *)(self + 32))->remove(key);
    ((M0843f3ac *)(self + 32))->insert(key, (A0843f3ac *)(self + 572));
    key = ((A0843f3ac *)(self + 1196))->id();
    if (((M0843f3ac *)(self + 32))->find(key) != -1)
        ((M0843f3ac *)(self + 32))->remove(key);
    ((M0843f3ac *)(self + 32))->insert(key, (A0843f3ac *)(self + 1196));
}
