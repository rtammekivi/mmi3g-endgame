/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-cse-skip-blocks */
void x08c6f5c4(char *o, int a, int b, int c, int d) __asm__("FUN_08c6f5c4");
char *x084ec5b0(char *o) __asm__("FUN_084ec5b0");
char *x084ec614(char *o) __asm__("FUN_084ec614");
char *x084ec538(char *o) __asm__("FUN_084ec538");
int z08c5d65c(char *a) __asm__("FUN_08c5d65c");
int y08c57118(char *a) __asm__("FUN_08c57118");

struct E0834c240 { int m_0; int m_4; };
struct L0834c240 { E0834c240 *find(int k) __asm__("FUN_0834c240"); };

struct D0835f96c {
    char pad[0x13c];
    int m_13c;
    char pad2[0x158 - 0x140];
    int m_158;
};

struct C0835f96c {
    int m_0;
    D0835f96c *m_4;
    int m_8;
    char *m_c;
    void init() __asm__("FUN_0835f96c");
};

void C0835f96c::init()
{
    x08c6f5c4(m_c, 0x455, 0x456, 0xc09, 0x450);
    x08c6f5c4(m_c, 0x452, 0x201, 0x204, 0x200);
    x08c6f5c4(m_c, 0x451, 0xc03, 0xfff, 0xfff);
    z08c5d65c(x084ec5b0(m_c));
    if (m_4->m_13c)
        x08c6f5c4(m_c, 0xca0, 0xca1, 0xca2, 0xca4);
    if (m_4->m_158) {
        int k = y08c57118(x084ec614(m_c) + 0x1a8);
        if (((L0834c240 *)((char *)m_4 + 68))->find(k)->m_4)
            z08c5d65c(x084ec538(m_c));
    }
}
