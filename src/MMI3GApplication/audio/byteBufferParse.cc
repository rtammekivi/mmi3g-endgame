/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct Buf09074 {
    char pad[16];
    unsigned m_len;
    unsigned char *data() const __asm__("FUN_0807d964");
};
struct C090741c8 {
    int m_0;
    unsigned short m_4;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    void parse(const Buf09074 &b) __asm__("FUN_090741c8");
};
void C090741c8::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (b.m_len > 10) {
        m_0 = p[0] << 8;
        m_0 += p[1];
        m_16 = p[2] & 1;
        m_20 = (p[2] & 2) > 0;
        m_24 = (p[2] & 4) > 0;
        m_28 = (p[2] & 8) > 0;
        m_32 = (p[2] & 16) > 0;
        m_36 = (p[2] & 32) > 0;
        m_40 = (p[2] & 64) > 0;
        p += 3;
        m_7 = *p++;
        m_8 = *p++;
        m_9 = *p++;
        m_10 = *p++;
        m_11 = *p++;
        m_4 = *p++ << 8;
        m_4 += *p++;
        m_12 = *p++;
    }
}

struct Str090748d4 {
    char *p;
    Str090748d4 &operator=(const char *s) __asm__("FUN_0806a1b8");
};
extern "C" {
void *memset090748d4(void *, int, unsigned) __asm__("FUN_0804b7cc");
void *memcpy090748d4(void *, const void *, unsigned) __asm__("FUN_08049910");
}
struct C090748d4 {
    Str090748d4 m_0;
    unsigned short m_4;
    unsigned short m_6;
    unsigned short m_8;
    unsigned short m_10;
    unsigned char m_12;
    void parse(const Buf09074 &b) __asm__("FUN_090748d4");
};
void C090748d4::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (!m_12) {
        char buf[128];
        int n = b.m_len;
        memset090748d4(buf, 0, 128);
        if (n > 127)
            n = 127;
        memcpy090748d4(buf, p, n);
        m_0 = buf;
    } else if (b.m_len > 7) {
        m_4 = p[0] << 8;
        m_4 += p[1];
        p += 2;
        m_6 = *p++ << 8;
        m_6 += *p++;
        m_8 = *p++ << 8;
        m_8 += *p++;
        m_10 = *p++ << 8;
        m_10 += *p++;
    }
}

struct C090746bc {
    unsigned short m_0;
    unsigned short m_2;
    unsigned short m_4;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    unsigned char m_12;
    unsigned char m_13;
    unsigned char m_14;
    unsigned char m_15;
    unsigned char m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    void parse(const Buf09074 &b) __asm__("FUN_090746bc");
};
void C090746bc::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (b.m_len > 16) {
        m_20 = p[0] & 1;
        m_24 = (p[0] & 2) > 0;
        m_28 = (p[0] & 4) > 0;
        m_32 = (p[0] & 8) > 0;
        m_36 = (p[0] & 16) > 0;
        m_7 = p[1];
        p += 2;
        m_8 = *p++;
        m_9 = *p++;
        m_10 = *p++;
        m_11 = *p++;
        m_0 = *p++ << 8;
        m_0 += *p++;
        m_2 = *p++ << 8;
        m_2 += *p++;
        m_4 = *p++ << 8;
        m_4 += *p++;
        m_12 = *p++;
        m_13 = *p++;
        m_14 = *p++;
        m_15 = *p++;
        m_16 = *p++;
    }
}

struct C090744f0 {
    unsigned short m_0;
    unsigned short m_2;
    int m_4;
    unsigned short m_8;
    unsigned short m_10;
    int m_12;
    unsigned short m_16;
    unsigned short m_18;
    unsigned short m_20;
    unsigned short m_22;
    int m_24;
    void parse(const Buf09074 &b) __asm__("FUN_090744f0");
};
void C090744f0::parse(const Buf09074 &b)
{
    unsigned char *p = b.data();
    if (b.m_len > 19) {
        m_0 = p[0] << 8;
        m_0 += p[1];
        p += 2;
        m_2 = *p++ << 8;
        m_2 += *p++;
        m_4 = *p++ << 8;
        m_4 += *p++;
        m_8 = *p++ << 8;
        m_8 += *p++;
        m_10 = *p++ << 8;
        m_10 += *p++;
        m_12 = *p++ << 8;
        m_12 += *p++;
        m_16 = *p++ << 8;
        m_16 += *p++;
        m_18 = *p++;
        m_20 = *p++ << 8;
        m_20 += *p++;
        m_22 = *p++;
        m_24 = *p++ << 8;
        m_24 += *p++;
    }
}
