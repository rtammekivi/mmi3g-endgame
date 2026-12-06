/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */

extern char vt085dd3f8[] __asm__("d_09592c08");
void b085dd3f8(int *a) __asm__("FUN_080757a0");
void f085dd3f8(int *a) __asm__("FUN_085dd3f8");

void f085dd3f8(int *a)
{
    a[0] = (int)vt085dd3f8;
    b085dd3f8(a);
}

void g087d2d94(char *a) __asm__("FUN_08776d68");
void h087d2d94(char *a) __asm__("FUN_08077774");
void f087d2d94(char *a) __asm__("FUN_087d2d94");

void f087d2d94(char *a)
{
    g087d2d94(a + 64);
    h087d2d94(a + 60);
    h087d2d94(a + 56);
}

void bs087b2bf0(int *a) __asm__("FUN_0808489c");
void *na087b2bf0(unsigned n) __asm__("FUN_0807e760");
void *ms087b2bf0(void *p, int v, unsigned n) __asm__("FUN_0804b7cc");
void f087b2bf0(int *a) __asm__("FUN_087b2bf0");

void f087b2bf0(int *a)
{
    bs087b2bf0(a);
    a[2] = (int)na087b2bf0(a[1] * 12);
    ms087b2bf0(a + 3, 0, 12);
}

extern char vt087b4a28[] __asm__("d_0960c454");
void d1087b4a28(void *p) __asm__("FUN_087b2bc8");
void d2087b4a28(void *p) __asm__("FUN_087b4964");
void d3087b4a28(void *p) __asm__("FUN_0878372c");
void d4087b4a28(void *p) __asm__("FUN_08466704");
void b087b4a28(void *p) __asm__("FUN_0918de38");
void f087b4a28(char *a) __asm__("FUN_087b4a28");

void f087b4a28(char *a)
{
    char *sub = a + 16;
    *(char **)a = vt087b4a28;
    *(char **)sub = vt087b4a28 + 24;
    d1087b4a28(a + 0xe8);
    d2087b4a28(a + 0xa4);
    d3087b4a28(a + 32);
    d4087b4a28(sub);
    b087b4a28(a);
}

extern char vt087ccacc[] __asm__("d_09624888");
void g087ccacc(void *a, int b) __asm__("FUN_087cc974");
void d1087ccacc(void *p) __asm__("FUN_087cbd44");
void d2087ccacc(void *p) __asm__("FUN_087cbc40");
void d3087ccacc(void *p) __asm__("FUN_087cbd14");
void d4087ccacc(void *p) __asm__("FUN_087cbce4");
void d5087ccacc(void *p) __asm__("FUN_08776d68");
void d6087ccacc(void *p) __asm__("FUN_080857fc");
void b087ccacc(void *p) __asm__("FUN_08f5b1f4");
void f087ccb88(char *a) __asm__("FUN_087ccb88");

void f087ccb88(char *a)
{
    char *sub = a + 4;
    *(char **)a = vt087ccacc;
    *(char **)(a + 4) = vt087ccacc + 76;
    *(char **)(a + 20) = vt087ccacc + 96;
    *(char **)(a + 24) = vt087ccacc + 108;
    g087ccacc(a, 0);
    d1087ccacc(a + 0x138);
    d2087ccacc(a + 0x110);
    d2087ccacc(a + 0xf8);
    d3087ccacc(a + 0x98);
    d4087ccacc(a + 80);
    d5087ccacc(a + 40);
    d6087ccacc(sub);
    b087ccacc(a);
}

extern char vtA087d2dec[] __asm__("d_09627e30");
extern char vtB087d2dec[] __asm__("d_09627ea4");
extern char vtC087d2dec[] __asm__("d_09627eb8");
extern char vtD087d2dec[] __asm__("d_09627ef8");
void g087d2dec(void *a) __asm__("FUN_087d2260");
void h087d2dec(int a, void *b) __asm__("FUN_0918d6cc");
void d1087d2dec(void *p) __asm__("FUN_087d2d94");
void d2087d2dec(void *p) __asm__("FUN_087d19ec");
void d3087d2dec(void *p) __asm__("FUN_0918de38");
void d4087d2dec(void *p) __asm__("FUN_08f5b1f4");
void d5087d2dec(void *p) __asm__("FUN_08456758");
void b087d2dec(void *p) __asm__("FUN_0878a408");
void f087d2ec8(char *a) __asm__("FUN_087d2ec8");

void f087d2ec8(char *a)
{
    char *s4 = a + 4;
    char *s20 = a + 20;
    char *s24 = a + 24;
    *(char **)a = vtA087d2dec;
    *(char **)(a + 4) = vtB087d2dec;
    *(char **)(a + 20) = vtC087d2dec;
    *(char **)(a + 24) = vtD087d2dec;
    g087d2dec(a);
    if (*(int *)(a + 40))
        *(int *)(a + 40) = 0;
    h087d2dec(*(int *)(a + 48), s24);
    d1087d2dec(a + 0xfc);
    d2087d2dec(a + 56);
    d3087d2dec(s24);
    d4087d2dec(s20);
    d5087d2dec(s4);
    b087d2dec(a);
}

extern char vt087af71c[] __asm__("d_09608e68");
void g087af71c(void *a, int b) __asm__("FUN_087ae884");
void h087af71c(int a) __asm__("FUN_08461f9c");
void d1087af71c(void *p) __asm__("FUN_08094ab4");
void d2087af71c(void *p) __asm__("FUN_08077774");
void d3087af71c(void *p) __asm__("FUN_0918c478");
void d4087af71c(void *p) __asm__("FUN_087af6ac");
void d5087af71c(void *p) __asm__("FUN_080857fc");
void d6087af71c(void *p) __asm__("FUN_08466704");
void b087af71c(void *p) __asm__("FUN_08463194");
void f087af808(char *a) __asm__("FUN_087af808");

void f087af808(char *a)
{
    char *s32 = a + 32;
    char *s16 = a + 16;
    *(char **)a = vt087af71c;
    *(char **)(a + 16) = vt087af71c + 28;
    *(char **)(a + 32) = vt087af71c + 48;
    g087af71c(a, 0);
    h087af71c(*(int *)(a + 52));
    d1087af71c(a + 0xe8);
    d2087af71c(a + 0xdc);
    d2087af71c(a + 0xd0);
    d2087af71c(a + 0xb4);
    d2087af71c(a + 0xb0);
    d2087af71c(a + 0xac);
    d3087af71c(a + 116);
    d4087af71c(a + 68);
    d5087af71c(s32);
    d6087af71c(s16);
    b087af71c(a);
}
