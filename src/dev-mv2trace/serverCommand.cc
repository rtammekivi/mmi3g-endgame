/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9W08049a84C1Ehht=0x08049a3c _ZN9W08049a84D1Ev=0x080499d4 _ZN9L08047e24ixEi=0x08048138 */

struct V0804e93c {
    int m[3];
    int m12;
    int m16;
    int m20;
};

struct W08049a84 {
    unsigned char m0[4];
    int m4[4];
    int m20;
    int m24;
    int m28;
    W08049a84(unsigned char x, unsigned char y, unsigned short z);
    ~W08049a84();
};

struct L08047e24 {
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    int count() const { return m_count; }
    int &operator[](int i);
};

struct M08049f30;
void put32(void *s, unsigned int v) __asm__("FUN_08049b54");
void put8(void *s, unsigned char v) __asm__("FUN_08049af0");
void send08047958(int to, char a, int b) __asm__("FUN_08047958");
void post0804a04c(void *q, W08049a84 *w) __asm__("FUN_0804a04c");
unsigned long long now08046b08(unsigned long long *t) __asm__("FUN_08046b08");
extern unsigned char versionMajor __asm__("d_08051934");
extern unsigned char versionMinor __asm__("d_08051936");
extern unsigned char versionPatch __asm__("d_08051938");

struct D08047d54 {
    char m0[0x20a0];
    char m20a0[0x2104 - 0x20a0];
    L08047e24 m2104;
    char m2114[0x21b0 - 0x2114];
    unsigned long long m21b0;
    void command(int cmd, int to) __asm__("FUN_0804814c");
};

static inline void setLength(W08049a84 &w)
{
    unsigned short n = w.m20;
    w.m0[2] = n;
    w.m0[3] = n >> 8;
}

void D08047d54::command(int cmd, int to)
{
    switch (cmd) {
    case 2:
        for (int i = 0; i < m2104.count(); i++)
            send08047958(m2104[i], 1, 0);
        now08046b08(&m21b0);
        break;
    case 1: {
        W08049a84 w(20, 1, 0);
        put32(&w.m4, m2104.m_count);
        put32(&w.m4, 0);
        setLength(w);
        post0804a04c(m20a0, &w);
        break;
    }
    case 4:
        for (int i = 0; i < m2104.count(); i++)
            send08047958(m2104[i], 5, 0);
        break;
    case 5:
        send08047958(to, 4, 1);
        break;
    case 6:
        send08047958(to, 4, 0);
        break;
    case 3:
        send08047958(to, 2, 0);
        break;
    case 7: {
        W08049a84 w(20, 4, 0);
        put32(&w.m4, 783);
        put8(&w.m4, versionMinor);
        put8(&w.m4, versionMajor);
        put8(&w.m4, 0);
        put8(&w.m4, versionPatch);
        setLength(w);
        post0804a04c(m20a0, &w);
        break;
    }
    case 8:
        for (int i = 0; i < m2104.count(); i++)
            send08047958(m2104[i], 7, 0);
        break;
    case 9:
        for (int i = 0; i < m2104.count(); i++)
            send08047958(m2104[i], 8, 0);
        break;
    case 12:
        send08047958(to, 16, 0);
        break;
    case 255:
        for (int i = 0; i < m2104.count(); i++)
            send08047958(m2104[i], 17, 0);
        break;
    }
}
