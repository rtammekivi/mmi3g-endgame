/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fy_parser;

int fy_residual_block(fy_parser *p, short *coef, int max, int a, int b, int c) __asm__("FUN_081d2ee0");
int fy_residual(fy_parser *p, short *coef, int max, int a, int b, int c) __asm__("FUN_081d2ec0");

int fy_residual(fy_parser *p, short *coef, int max, int a, int b, int c)
{
    return fy_residual_block(p, coef, max, a, b, c);
}
