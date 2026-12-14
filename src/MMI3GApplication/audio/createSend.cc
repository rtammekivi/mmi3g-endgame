/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: __fpscr_values=0x09a61230 */

struct D0906538c {
    void setValue(const float &v) { m_52 = v; }
    void setIndex(const int &v) { m_56 = v; }
    char m_0[52];
    float m_52;
    int m_56;
};
struct M0906538c {
    char m_0[56];
    D0906538c m_data;
};
struct C0906538c {
    M0906538c *create(int kind) __asm__("FUN_09065074");
    void send(M0906538c *m) __asm__("FUN_08093164");
    void f(int index, float value) __asm__("FUN_0906538c");
};

void C0906538c::f(int index, float value)
{
    M0906538c *m = create(0);
    m->m_data.setValue(value);
    m->m_data.setIndex(index);
    send(m);
}

struct T09065408 {
    T09065408 &operator=(const T09065408 &o) __asm__("FUN_090617c8");
    int m_0;
};
struct D09065408 {
    void setFirst(const int &v) { m_64 = v; }
    void setSecond(const T09065408 &v) { m_68 = v; }
    char m_0[64];
    int m_64;
    T09065408 m_68;
};
struct M09065408 {
    char m_0[56];
    D09065408 m_data;
};
struct C09065408 {
    M09065408 *create(int kind) __asm__("FUN_09065074");
    void send(M09065408 *m) __asm__("FUN_08093164");
    void f(const int &first, const T09065408 &second) __asm__("FUN_09065408");
};

void C09065408::f(const int &first, const T09065408 &second)
{
    M09065408 *m = create(2);
    m->m_data.setFirst(first);
    m->m_data.setSecond(second);
    send(m);
}

struct T090652d8_24 {
    T090652d8_24 & operator=(const T090652d8_24 &o) __asm__("FUN_09061834");
    char m_0[4];
};
struct D090652d8 {
    char m_pad0[36];
    T090652d8_24 m_36;
    void set36(const T090652d8_24 &v) { m_36 = v; }
    char m_pad40[4];
    short m_44;
    void set44(const short &v) { m_44 = v; }
    char m_pad46[2];
    int m_48;
    void set48(const int &v) { m_48 = v; }
};
struct M090652d8 {
    char m_0[56];
    D090652d8 m_data;
};
struct C090652d8 {
    M090652d8 *create(int kind) __asm__("FUN_09065074");
    void send(M090652d8 *m) __asm__("FUN_08093164");
    void f(const T090652d8_24 &a, short b, int c) __asm__("FUN_090652d8");
};

void C090652d8::f(const T090652d8_24 &a, short b, int c)
{
    M090652d8 *m = create(50);
    m->m_data.set36(a);
    m->m_data.set44(b);
    m->m_data.set48(c);
    send(m);
}

struct T09066070_124 {
    T09066070_124 & operator=(const T09066070_124 &o) __asm__("FUN_085655c4");
    char m_0[4];
};
struct D09066070 {
    char m_pad0[44];
    short m_44;
    void set44(const short &v) { m_44 = v; }
    char m_pad46[2];
    int m_48;
    void set48(const int &v) { m_48 = v; }
    char m_pad52[240];
    T09066070_124 m_292;
    void set292(const T09066070_124 &v) { m_292 = v; }
};
struct M09066070 {
    char m_0[56];
    D09066070 m_data;
};
struct C09066070 {
    M09066070 *create(int kind) __asm__("FUN_09065074");
    void send(M09066070 *m) __asm__("FUN_08093164");
    void f(const T09066070_124 &a, short b, int c) __asm__("FUN_09066070");
};

void C09066070::f(const T09066070_124 &a, short b, int c)
{
    M09066070 *m = create(51);
    m->m_data.set292(a);
    m->m_data.set44(b);
    m->m_data.set48(c);
    send(m);
}

struct D09065bb8 {
    char m_pad0[552];
    short m_552;
    void set552(const short &v) { m_552 = v; }
    char m_pad554[2];
    int m_556;
    void set556(const int &v) { m_556 = v; }
    short m_560;
    void set560(const short &v) { m_560 = v; }
};
struct M09065bb8 {
    char m_0[56];
    D09065bb8 m_data;
};
struct C09065bb8 {
    M09065bb8 *create(int kind) __asm__("FUN_09065074");
    void send(M09065bb8 *m) __asm__("FUN_08093164");
    void f(const short a, const int &c, const short d) __asm__("FUN_09065bb8");
};

void C09065bb8::f(const short a, const int &c, const short d)
{
    M09065bb8 *m = create(53);
    m->m_data.set552(a);
    m->m_data.set556(c);
    m->m_data.set560(d);
    send(m);
}

struct T09066120_4c {
    T09066120_4c & operator=(const T09066120_4c &o) __asm__("FUN_085655c4");
    char m_0[104];
};
struct T09066120_b4 {
    T09066120_b4 & operator=(const T09066120_b4 &o) __asm__("FUN_085655c4");
    char m_0[104];
};
struct D09066120 {
    char m_pad0[76];
    T09066120_4c m_76;
    void set76(const T09066120_4c &v) { m_76 = v; }
    T09066120_b4 m_180;
    void set180(const T09066120_b4 &v) { m_180 = v; }
};
struct M09066120 {
    char m_0[56];
    D09066120 m_data;
};
struct C09066120 {
    M09066120 *create(int kind) __asm__("FUN_09065074");
    void send(M09066120 *m) __asm__("FUN_08093164");
    void f(const T09066120_4c &a, const T09066120_b4 &b) __asm__("FUN_09066120");
};

void C09066120::f(const T09066120_4c &a, const T09066120_b4 &b)
{
    M09066120 *m = create(21);
    m->m_data.set76(a);
    m->m_data.set180(b);
    send(m);
}
