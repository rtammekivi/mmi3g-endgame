/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
int nv_frame_rate_code(void *self, const float &f) __asm__("FUN_080d34a0");
int nv_frame_rate_code(void *self, const float &f)
{
    if (f >= 7.4f && f <= 7.6f)
        return 1;
    if (f >= 9.9f && f <= 10.1f)
        return 2;
    if (f >= 14.9f && f <= 15.1f)
        return 3;
    if (f >= 23.9f && f <= 24.1f)
        return 4;
    if (f >= 24.9f && f <= 25.1f)
        return 5;
    if (f >= 29.96f && f <= 29.98f)
        return 6;
    if (f > 29.98f && f <= 30.1f)
        return 7;
    return 0;
}
