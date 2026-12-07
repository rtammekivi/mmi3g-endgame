/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void base(void *p) __asm__("FUN_08075388");
void sub1(void *p) __asm__("FUN_080b44a4");
void sub2(void *p) __asm__("FUN_0876c280");
int create(int a, void *b, int c) __asm__("FUN_084dff14");
int proxy(const char *n) __asm__("FUN_0876b654");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void send(int p, unsigned id, void *q) __asm__("FUN_0876b728");

extern char vtA[] __asm__("d_096cbcd4");
extern char vtB[] __asm__("d_096cbd0c");
extern char vtC[] __asm__("d_096cbd20");
extern const char name[] __asm__("s_096cc2dc");
extern const char file[] __asm__("s_096cc2ec");

struct E25 {
    char *vt;
    char m_4[16];
    char *m_14;
    char m_18[12];
    char m_24[16];
    char *m_24p;
};

void f0891cc0c(int *p, int a) __asm__("FUN_0891cc0c");

void f0891cc0c(int *p, int a)
{
    base(p);
    sub1(p + 5);
    sub2(p + 9);
    p[0] = (int)vtA;
    p[13] = a;
    p[5] = (int)vtB;
    p[9] = (int)vtC;
    p[14] = create(1, p + 5, 0);
    int r = proxy(name);
    p[16] = 0;
    p[15] = r;
    p[17] = 0x7fffffff;
    if (!r)
        hbAssertFailed(66, file);
    send(p[15], 0xc0000008, p + 9);
}

extern char vtA3[] __asm__("d_096cb064");
extern char vtB3[] __asm__("d_096cb09c");
extern char vtC3[] __asm__("d_096cb0b0");
extern const char name3[] __asm__("s_096cb614");
extern const char file3[] __asm__("s_096cb0bc");

void f0891b754(int *p, int a) __asm__("FUN_0891b754");

void f0891b754(int *p, int a)
{
    base(p);
    sub1(p + 5);
    sub2(p + 9);
    p[0] = (int)vtA3;
    p[14] = a;
    p[5] = (int)vtB3;
    p[9] = (int)vtC3;
    p[15] = create(1, p + 5, 0);
    int r = proxy(name3);
    ((char *)p)[69] = 0;
    p[16] = r;
    p[18] = 0;
    if (!r)
        hbAssertFailed(74, file3);
    send(p[16], 0xc0000008, p + 9);
    send(p[16], 0xc0000003, p + 9);
}
