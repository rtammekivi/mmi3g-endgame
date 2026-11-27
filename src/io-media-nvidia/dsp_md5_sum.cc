/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct md5_ctx {
    unsigned int state[4];
    unsigned int count[2];
    unsigned char buffer[64];
};

void md5_update(md5_ctx *c, const void *p, unsigned int n) __asm__("FUN_08159960");
void md5_final(md5_ctx *c, char *sum) __asm__("FUN_08159aa0");

void dsp_sum(const void *p, unsigned int n, char *sum) __asm__("FUN_08159ba0");
void dsp_sum(const void *p, unsigned int n, char *sum)
{
    md5_ctx c;
    c.count[1] = 0;
    c.count[0] = 0;
    c.state[0] = 0x67452301;
    c.state[1] = 0xefcdab89;
    c.state[2] = 0x98badcfe;
    c.state[3] = 0x10325476;
    md5_update(&c, p, n);
    md5_final(&c, sum);
}
