/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile960430c[] __asm__("s_0960430c");

struct T087a6d3c {
    char m_raw[16];
};

void copy087a6d3c(T087a6d3c *dst, const T087a6d3c *src, int n) __asm__("FUN_087a6d3c");

void copy087a6d3c(T087a6d3c *dst, const T087a6d3c *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile960430c);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}
