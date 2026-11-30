/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pc_proxy {
    int compare(unsigned op, unsigned short a, unsigned short b) __asm__("FUN_08266100");
    int exec(int a, int b, int c, unsigned short w) __asm__("FUN_08266200");
    int run(int a, int b, int c, unsigned short w, int imm, int r) __asm__("FUN_08266240");
};

int pc_proxy::compare(unsigned op, unsigned short a, unsigned short b)
{
    switch (op) {
    case 1:
        return (a & b) != 0;
    case 2:
        return a == b;
    case 3:
        return a != b;
    case 4:
        return a >= b;
    case 5:
        return a > b;
    case 6:
        return a <= b;
    case 7:
        return a < b;
    }
    return 0;
}

int pc_proxy::exec(int a, int b, int c, unsigned short w)
{
    int imm = w >> 7 & 1;
    int r = w & 31;
    return run(a, b, c, w, imm, r);
}
