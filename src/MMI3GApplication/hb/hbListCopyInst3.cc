/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char file_093d379c[] __asm__("s_093d379c");
extern const char file_093d7040[] __asm__("s_093d7040");

struct E08062c80 {
    E08062c80 &operator=(const E08062c80 &e) __asm__("FUN_08063028");
    char m_d[4];
};
void copy08062c80(E08062c80 *dst, const E08062c80 *src, int n) __asm__("FUN_08062c80");
void copy08062c80(E08062c80 *dst, const E08062c80 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_093d379c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

struct E0808b680 {
    E0808b680 &operator=(const E0808b680 &e) __asm__("FUN_0808b660");
    char m_d[4];
};
void copy0808b680(E0808b680 *dst, const E0808b680 *src, int n) __asm__("FUN_0808b680");
void copy0808b680(E0808b680 *dst, const E0808b680 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_093d7040);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

extern const char file_09936848[] __asm__("s_09936848");
struct I08f803f8 {
    char m[7];
};
struct E08f803f8 {
    I08f803f8 i;
} __attribute__((aligned(8)));
void copy08f803f8(E08f803f8 *dst, const E08f803f8 *src, int n) __asm__("FUN_08f803f8");
void copy08f803f8(E08f803f8 *dst, const E08f803f8 *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, file_09936848);
        return;
    }
    while (n-- > 0) {
        E08f803f8 *d = &dst[n];
        d->i = src[n].i;
    }
}
