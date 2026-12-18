/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: */

extern unsigned int crcTable[256] __asm__("d_08074ed8");
unsigned int crc32(const char *p, unsigned int n) __asm__("FUN_0806a670");

unsigned int crc32(const char *p, unsigned int n)
{
    unsigned int c = ~0u;
    if (p) {
        if (n) {
            do {
                c = crcTable[(*p++ ^ c) & 0xff] ^ (c >> 8);
            } while (--n);
        }
    }
    return ~c;
}
