/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9W08049a84C1Ehht=0x08049a3c _ZN9W08049a84D1Ev=0x080499d4 _ZN9L08047a00D1Ev=0x08047a00 _ZN9L08047a006appendERKc=0x08048628 _ZN9U08047a6cC1Eiti=0x08047bf0 _ZN9U08047a6cD1Ev=0x08047a28 _ZN9U08047a6c5clearEv=0x080479e4 _ZN9U08047a6c3addEiiP9V0804e93ct=0x08047ff8 _ZN9E08047ba4C1ERKtRK9U08047a6c=0x08047ba4 _ZN9E08047ba4D1Ev=0x08047a54 _ZN9L08047e646appendERK9E08047ba4=0x080489a0 _ZN9L08047e646removeERK9E08047ba4=0x08048a34 _ZNK9L08047e647indexOfERK9E08047ba4=0x08047c5c _ZN9L08047e64ixEi=0x08047c90 */

struct V0804e93c {
    int m[3];
    int m12;
    int m16;
    int m20;
};

struct W08049a84 {
    unsigned char m0[4];
    V0804e93c m4;
    int m28;
    W08049a84(unsigned char x, unsigned char y, unsigned short z);
    ~W08049a84();
    unsigned short length() const { return m0[2] | m0[3] << 8; }
    void setLength()
    {
        unsigned short n = m4.m16;
        m0[2] = n;
        m0[3] = n >> 8;
    }
};

struct L08047a00 {
    int m[4];
    ~L08047a00();
    void append(const char &c);
};

struct T08049cd4 {
    int m[3];
    V0804e93c m12;
};

struct U08047a6c {
    int m0;
    short m4;
    short m6;
    T08049cd4 m8;
    L08047a00 m44;
    U08047a6c(int a, unsigned short b, int c);
    ~U08047a6c();
    void clear();
    void add(int to, int index, V0804e93c *s, unsigned short n);
};

struct E08047ba4 {
    unsigned short key;
    U08047a6c value;
    E08047ba4(const unsigned short &k, const U08047a6c &v);
    ~E08047ba4();
};

struct L08047e64 {
    L08047e64();
    ~L08047e64();
    int m_count;
    int m_capacity;
    E08047ba4 *m_data;
    E08047ba4 m_default;
    void append(const E08047ba4 &e);
    void remove(const E08047ba4 &e);
    int indexOf(const E08047ba4 &e) const;
    E08047ba4 &operator[](int i);
};

unsigned char read1(V0804e93c *s) __asm__("FUN_08049c48");
unsigned short read2(V0804e93c *s) __asm__("FUN_08049c68");
int read4(V0804e93c *s) __asm__("FUN_08049c92");
void put8(void *s, unsigned char v) __asm__("FUN_08049af0");
void put32(void *s, unsigned int v) __asm__("FUN_08049b54");
void putLong(void *s, const int *v) __asm__("FUN_08049d6c");
void putShort(void *s, const unsigned short *v) __asm__("FUN_08049d98");
void send08047958(int to, char a, int b) __asm__("FUN_08047958");
void post0804a04c(void *q, W08049a84 *w) __asm__("FUN_0804a04c");
void start0804a330(void *t) __asm__("FUN_0804a330");

struct D08047d54 {
    char m0[0x20a0];
    char m20a0[0x211c - 0x20a0];
    int m211c;
    L08047e64 m2120;
    U08047a6c m216c;
    void command(int cmd, int to) __asm__("FUN_0804814c");
    void receive(W08049a84 &w) __asm__("FUN_08048a6c");
};

void D08047d54::receive(W08049a84 &w)
{
    V0804e93c *s = &w.m4;
    s->m20 = 0;
    switch (w.m0[0]) {
    case 0:
        if (read1(s) == 0) {
            W08049a84 a(0, 0, 0);
            put8(&a.m4, 1);
            put8(&a.m4, 0);
            put8(&a.m4, 1);
            put8(&a.m4, 0);
            put32(&a.m4, 0);
            a.setLength();
            post0804a04c(m20a0, &a);
        }
        m211c = 1;
        start0804a330(m20a0);
        break;
    case 3:
        if (w.m0[1] == 0) {
            W08049a84 a(3, 1, 0);
            put32(&a.m4, read4(s));
            a.setLength();
            post0804a04c(m20a0, &a);
        }
        break;
    case 19: {
        int to = read4(s);
        command(w.m0[1], to);
        break;
    }
    case 35: {
        int to = read4(s);
        short first = read2(s);
        short last = read2(s);
        unsigned char level = read1(s);
        while (last - first >= 0) {
            int left = last - first + 1;
            if (left > 255)
                left = 255;
            short n = left;
            send08047958(to, 11, (unsigned short)first | ((unsigned char)n << 8 | level) << 16);
            first += n;
        }
        break;
    }
    case 25:
    case 43: {
        int to = read4(s);
        unsigned short id = read2(s);
        unsigned char level = read1(s);
        send08047958(to, 3, id | level << 16);
        break;
    }
    case 44: {
        int to = read4(s);
        short first = read2(s);
        short last = read2(s);
        unsigned char level = read1(s);
        while (last - first >= 0) {
            int left = last - first + 1;
            if (left > 255)
                left = 255;
            short n = left;
            send08047958(to, 15, (unsigned short)first | ((unsigned char)n << 8 | level) << 16);
            first += n;
        }
        break;
    }
    case 29: {
        int to = read4(s);
        unsigned short id = read2(s);
        unsigned short seq = read2(s);
        int size = read4(s);
        unsigned short count = read2(s);
        int flags = read1(s);
        U08047a6c u(to, count, flags);
        putShort(&u.m8, &id);
        putShort(&u.m8, &seq);
        putLong(&u.m8, &size);
        if (count != 0) {
            m2120.append(E08047ba4(seq, u));
        } else {
            u.clear();
        }
        break;
    }
    case 32: {
        unsigned short seq = read2(s);
        int i = m2120.indexOf(E08047ba4(seq, m216c));
        if (i != -1) {
            U08047a6c &u = m2120[i].value;
            char c = w.m0[1];
            u.m44.append(c);
        }
        break;
    }
    case 31: {
        int id = w.m0[1];
        int index = read2(s);
        unsigned short seq = read2(s);
        int i = m2120.indexOf(E08047ba4(seq, m216c));
        if (i != -1) {
            U08047a6c &u = m2120[i].value;
            u.add(id, index, s, w.length() - 4);
            if ((unsigned short)u.m4 == (unsigned short)u.m6) {
                u.clear();
                m2120.remove(E08047ba4(seq, m216c));
            }
        }
        break;
    }
    case 37: {
        int to = read4(s);
        send08047958(to, 13, w.m0[1]);
        break;
    }
    }
}
