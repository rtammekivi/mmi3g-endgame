/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: MmSetResourceValue=0x08086d40 */
extern const char str_mmf[] __asm__("s_082a18d0");
extern const char msg_config[] __asm__("s_082a1ef0");
extern const char str_low_water[] __asm__("s_082a1f28");
extern const char msg_no_low[] __asm__("s_082a1f3c");
extern const char str_high_water[] __asm__("s_082a1f6c");
extern const char msg_no_high[] __asm__("s_082a1f80");
extern const char str_max_bytes[] __asm__("s_082a1fb0");

void io_log(const char *module, int level, const char *fmt, ...) __asm__("FUN_0807c420");
int MmSetResourceValue(void *mm, const char *name, void *value);

int mmf_queue_config(void *f, unsigned size, short hw_pct, short lw_pct, short rate) __asm__("FUN_080832e0");

int mmf_queue_config(void *f, unsigned size, short hw_pct, short lw_pct, short rate)
{
    unsigned lw, hw, max;
    int r;

    hw = 0;
    lw = 0;
    max = -1;
    if (size) {
        max = size / 8 * rate / 1000;
        lw = max * lw_pct / 100;
        hw = max * hw_pct / 100;
    }
    io_log(str_mmf, 5, msg_config, max, lw, hw);
    r = MmSetResourceValue(f, str_low_water, &lw);
    if (r)
        io_log(str_mmf, 7, msg_no_low);
    else {
        r = MmSetResourceValue(f, str_high_water, &hw);
        if (r)
            io_log(str_mmf, 7, msg_no_high);
        else {
            r = MmSetResourceValue(f, str_max_bytes, &max);
            if (r)
                io_log(str_mmf, 7, msg_no_high);
        }
    }
    return r;
}
