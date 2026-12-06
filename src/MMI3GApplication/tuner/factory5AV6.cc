/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T09121850C1EPKiii=0x09121ddc _ZN9T09121850nwEj=0x0807e738 _ZN9T09138a54C1EPKiii=0x0913a728 _ZN9T09138a54nwEj=0x0807e738 _ZN9T0913fd04C1EPKiii=0x091411dc _ZN9T0913fd04nwEj=0x0807e738 _ZN9T09167004C1EPKiii=0x09167cd0 _ZN9T09167004nwEj=0x0807e738 _ZN9T09176b38C1EPKiii=0x09178890 _ZN9T09176b38nwEj=0x0807e738 _ZN9T091790c4C1EPKiii=0x091796d4 _ZN9T091790c4nwEj=0x0807e738 _ZN9T0917a5b8C1EPKiii=0x0917c3c8 _ZN9T0917a5b8nwEj=0x0807e738 _ZN9T09189c50C1EPKiii=0x0918a9fc _ZN9T09189c50nwEj=0x0807e738 _ZN9T0918b038C1EPKiii=0x0918beac _ZN9T0918b038nwEj=0x0807e738 _ZN9T091af8ccC1EPKiii=0x091b0d0c _ZN9T091af8ccnwEj=0x0807e738 _ZN9T091c7cecC1EPKiii=0x091c8bd4 _ZN9T091c7cecnwEj=0x0807e738 _ZN9T091c92d8C1EPKiii=0x091ca158 _ZN9T091c92d8nwEj=0x0807e738 _ZN9T091cacacC1EPKiii=0x091cc0b0 _ZN9T091cacacnwEj=0x0807e738 _ZN9T091cccf4C1EPKiii=0x091ce14c _ZN9T091cccf4nwEj=0x0807e738 _ZN9T091cf014C1EPKiii=0x091d07f0 _ZN9T091cf014nwEj=0x0807e738 */

struct T09121850 {
    T09121850(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[20];
};

struct X09121850 {
    int reg(T09121850 *t) __asm__("FUN_0806ebec");
};

int create09121850(X09121850 *a, const int *p) __asm__("FUN_09121850");

int create09121850(X09121850 *a, const int *p)
{
    T09121850 *t = new T09121850(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T09138a54 {
    T09138a54(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[60];
};

struct X09138a54 {
    int reg(T09138a54 *t) __asm__("FUN_0806ebec");
};

int create09138a54(X09138a54 *a, const int *p) __asm__("FUN_09138a54");

int create09138a54(X09138a54 *a, const int *p)
{
    T09138a54 *t = new T09138a54(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T0913fd04 {
    T0913fd04(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[56];
};

struct X0913fd04 {
    int reg(T0913fd04 *t) __asm__("FUN_0806ebec");
};

int create0913fd04(X0913fd04 *a, const int *p) __asm__("FUN_0913fd04");

int create0913fd04(X0913fd04 *a, const int *p)
{
    T0913fd04 *t = new T0913fd04(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T09167004 {
    T09167004(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[16];
};

struct X09167004 {
    int reg(T09167004 *t) __asm__("FUN_0806ebec");
};

int create09167004(X09167004 *a, const int *p) __asm__("FUN_09167004");

int create09167004(X09167004 *a, const int *p)
{
    T09167004 *t = new T09167004(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T09176b38 {
    T09176b38(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[36];
};

struct X09176b38 {
    int reg(T09176b38 *t) __asm__("FUN_0806ebec");
};

int create09176b38(X09176b38 *a, const int *p) __asm__("FUN_09176b38");

int create09176b38(X09176b38 *a, const int *p)
{
    T09176b38 *t = new T09176b38(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091790c4 {
    T091790c4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[16];
};

struct X091790c4 {
    int reg(T091790c4 *t) __asm__("FUN_0806ebec");
};

int create091790c4(X091790c4 *a, const int *p) __asm__("FUN_091790c4");

int create091790c4(X091790c4 *a, const int *p)
{
    T091790c4 *t = new T091790c4(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T0917a5b8 {
    T0917a5b8(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[52];
};

struct X0917a5b8 {
    int reg(T0917a5b8 *t) __asm__("FUN_0806ebec");
};

int create0917a5b8(X0917a5b8 *a, const int *p) __asm__("FUN_0917a5b8");

int create0917a5b8(X0917a5b8 *a, const int *p)
{
    T0917a5b8 *t = new T0917a5b8(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T09189c50 {
    T09189c50(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[16];
};

struct X09189c50 {
    int reg(T09189c50 *t) __asm__("FUN_0806ebec");
};

int create09189c50(X09189c50 *a, const int *p) __asm__("FUN_09189c50");

int create09189c50(X09189c50 *a, const int *p)
{
    T09189c50 *t = new T09189c50(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T0918b038 {
    T0918b038(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[20];
};

struct X0918b038 {
    int reg(T0918b038 *t) __asm__("FUN_0806ebec");
};

int create0918b038(X0918b038 *a, const int *p) __asm__("FUN_0918b038");

int create0918b038(X0918b038 *a, const int *p)
{
    T0918b038 *t = new T0918b038(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091af8cc {
    T091af8cc(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[40];
};

struct X091af8cc {
    int reg(T091af8cc *t) __asm__("FUN_0806ebec");
};

int create091af8cc(X091af8cc *a, const int *p) __asm__("FUN_091af8cc");

int create091af8cc(X091af8cc *a, const int *p)
{
    T091af8cc *t = new T091af8cc(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091c7cec {
    T091c7cec(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[20];
};

struct X091c7cec {
    int reg(T091c7cec *t) __asm__("FUN_0806ebec");
};

int create091c7cec(X091c7cec *a, const int *p) __asm__("FUN_091c7cec");

int create091c7cec(X091c7cec *a, const int *p)
{
    T091c7cec *t = new T091c7cec(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091c92d8 {
    T091c92d8(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[20];
};

struct X091c92d8 {
    int reg(T091c92d8 *t) __asm__("FUN_0806ebec");
};

int create091c92d8(X091c92d8 *a, const int *p) __asm__("FUN_091c92d8");

int create091c92d8(X091c92d8 *a, const int *p)
{
    T091c92d8 *t = new T091c92d8(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091cacac {
    T091cacac(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[36];
};

struct X091cacac {
    int reg(T091cacac *t) __asm__("FUN_0806ebec");
};

int create091cacac(X091cacac *a, const int *p) __asm__("FUN_091cacac");

int create091cacac(X091cacac *a, const int *p)
{
    T091cacac *t = new T091cacac(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091cccf4 {
    T091cccf4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[60];
};

struct X091cccf4 {
    int reg(T091cccf4 *t) __asm__("FUN_0806ebec");
};

int create091cccf4(X091cccf4 *a, const int *p) __asm__("FUN_091cccf4");

int create091cccf4(X091cccf4 *a, const int *p)
{
    T091cccf4 *t = new T091cccf4(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

struct T091cf014 {
    T091cf014(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_0[40];
    int m_v;
    char m_pad[52];
};

struct X091cf014 {
    int reg(T091cf014 *t) __asm__("FUN_0806ebec");
};

int create091cf014(X091cf014 *a, const int *p) __asm__("FUN_091cf014");

int create091cf014(X091cf014 *a, const int *p)
{
    T091cf014 *t = new T091cf014(p + 2, 517, *p);
    t->m_v = p[1];
    return a->reg(t);
}

