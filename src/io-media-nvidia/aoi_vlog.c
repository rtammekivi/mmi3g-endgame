/* asmtree-cflags: -gcc=2.95 -O1 */
typedef struct {
    long *next_o;
    long *next_o_limit;
    float *next_fp;
    float *next_fp_limit;
    long *next_stack;
} va_list;

extern const char str_aoi[] __asm__("s_082a263c");

void io_vlog(const char *module, int level, const char *fmt, va_list ap) __asm__("FUN_0807c260");
void aoi_vlog(int level, const char *fmt, va_list ap) __asm__("FUN_08088920");

void aoi_vlog(int level, const char *fmt, va_list ap)
{
    io_vlog(str_aoi, level, fmt, ap);
}
