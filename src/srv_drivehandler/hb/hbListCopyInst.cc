/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: __movstrSI12_i4=0x08074460 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char file_0807526c[] __asm__("s_0807526c");
extern const char file_08076420[] __asm__("s_08076420");
extern const char file_0807664c[] __asm__("s_0807664c");
extern const char file_08076804[] __asm__("s_08076804");
extern const char file_08076a8c[] __asm__("s_08076a8c");
extern const char file_08076e68[] __asm__("s_08076e68");
extern const char file_08076f9c[] __asm__("s_08076f9c");
extern const char file_08077720[] __asm__("s_08077720");
extern const char file_08077b54[] __asm__("s_08077b54");
extern const char file_0807948c[] __asm__("s_0807948c");
extern const char file_0807b3c0[] __asm__("s_0807b3c0");
extern const char file_0807dc1c[] __asm__("s_0807dc1c");
extern const char file_08075dbc[] __asm__("s_08075dbc");
extern const char file_08075df0[] __asm__("s_08075df0");
extern const char file_080762c8[] __asm__("s_080762c8");
extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

struct E08044168 {
    E08044168 &operator=(const E08044168 &e) __asm__("FUN_0804414c");
    char m_d[8];
};
void copy08044168(E08044168 *dst, const E08044168 *src, int n) __asm__("FUN_08044168");
void copy08044168(E08044168 *dst, const E08044168 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807526c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0804a0b8 {
    E0804a0b8 &operator=(const E0804a0b8 &e) __asm__("FUN_08049e48");
    char m_d[12];
};
void copy0804a0b8(E0804a0b8 *dst, const E0804a0b8 *src, int n) __asm__("FUN_0804a0b8");
void copy0804a0b8(E0804a0b8 *dst, const E0804a0b8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076420);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0804ba54 {
    E0804ba54 &operator=(const E0804ba54 &e) __asm__("FUN_0804ae44");
    char m_d[12];
};
void copy0804ba54(E0804ba54 *dst, const E0804ba54 *src, int n) __asm__("FUN_0804ba54");
void copy0804ba54(E0804ba54 *dst, const E0804ba54 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807664c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0804d304 {
    E0804d304 &operator=(const E0804d304 &e) __asm__("FUN_0804d2e8");
    char m_d[8];
};
void copy0804d304(E0804d304 *dst, const E0804d304 *src, int n) __asm__("FUN_0804d304");
void copy0804d304(E0804d304 *dst, const E0804d304 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076804);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0804d628 {
    E0804d628 &operator=(const E0804d628 &e) __asm__("FUN_0804d60c");
    char m_d[8];
};
void copy0804d628(E0804d628 *dst, const E0804d628 *src, int n) __asm__("FUN_0804d628");
void copy0804d628(E0804d628 *dst, const E0804d628 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076804);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copy0804f624(long long *dst, const long long *src, int n) __asm__("FUN_0804f624");
void copy0804f624(long long *dst, const long long *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076a8c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E080527b4 { int m[3]; };
void copy080527b4(E080527b4 *dst, const E080527b4 *src, int n) __asm__("FUN_080527b4");
void copy080527b4(E080527b4 *dst, const E080527b4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076e68);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E08053d54 {
    E08053d54 &operator=(const E08053d54 &e) __asm__("FUN_08053d38");
    char m_d[8];
};
void copy08053d54(E08053d54 *dst, const E08053d54 *src, int n) __asm__("FUN_08053d54");
void copy08053d54(E08053d54 *dst, const E08053d54 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08076f9c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E08057bb8 { int m[7]; };
void copy08057bb8(E08057bb8 *dst, const E08057bb8 *src, int n) __asm__("FUN_08057bb8");
void copy08057bb8(E08057bb8 *dst, const E08057bb8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08077720);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0805a99c {
    E0805a99c &operator=(const E0805a99c &e) __asm__("FUN_0805a7f4");
    char m_d[24];
};
void copy0805a99c(E0805a99c *dst, const E0805a99c *src, int n) __asm__("FUN_0805a99c");
void copy0805a99c(E0805a99c *dst, const E0805a99c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_08077b54);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E08062fbc {
    E08062fbc &operator=(const E08062fbc &e) __asm__("FUN_08062f90");
    char m_d[16];
};
void copy08062fbc(E08062fbc *dst, const E08062fbc *src, int n) __asm__("FUN_08062fbc");
void copy08062fbc(E08062fbc *dst, const E08062fbc *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807948c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0806b3c4 {
    E0806b3c4 &operator=(const E0806b3c4 &e) __asm__("FUN_0806b064");
    char m_d[16];
};
void copy0806b3c4(E0806b3c4 *dst, const E0806b3c4 *src, int n) __asm__("FUN_0806b3c4");
void copy0806b3c4(E0806b3c4 *dst, const E0806b3c4 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807b3c0);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0806bf5c {
    E0806bf5c &operator=(const E0806bf5c &e) __asm__("FUN_0806bdbc");
    char m_d[8];
};
void copy0806bf5c(E0806bf5c *dst, const E0806bf5c *src, int n) __asm__("FUN_0806bf5c");
void copy0806bf5c(E0806bf5c *dst, const E0806bf5c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807b3c0);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E080728cc { int m[3]; };
void copy080728cc(E080728cc *dst, const E080728cc *src, int n) __asm__("FUN_080728cc");
void copy080728cc(E080728cc *dst, const E080728cc *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_0807dc1c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

void copy08046bac(short *dst, const short *src, int n) __asm__("FUN_08046bac");
void copy08046bac(short *dst, const short *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(131, file_08075dbc);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(short));
}

void copy08047084(int *dst, const int *src, int n) __asm__("FUN_08047084");
void copy08047084(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(159, file_08075df0);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(int));
}

void copy080490b8(int *dst, const int *src, int n) __asm__("FUN_080490b8");
void copy080490b8(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(145, file_080762c8);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(int));
}

void copy0804adac(int *dst, const int *src, int n) __asm__("FUN_0804adac");
void copy0804adac(int *dst, const int *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(173, file_0807664c);
        return;
    }
    if (n > 0)
        memcpy(dst, src, n * sizeof(int));
}
