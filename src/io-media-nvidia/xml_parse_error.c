/* asmtree-cflags: -gcc=2.95 -O1 */
typedef struct {
    long *next_o;
    long *next_o_limit;
    float *next_fp;
    float *next_fp_limit;
    long *next_stack;
} va_list;

#define va_start(AP, LASTARG) \
    __extension__ ({ \
        (AP).next_fp = (float *)__builtin_saveregs(); \
        (AP).next_fp_limit = (AP).next_fp + (__builtin_args_info(1) < 8 ? 8 - __builtin_args_info(1) : 0); \
        (AP).next_o = (long *)(AP).next_fp_limit; \
        (AP).next_o_limit = (AP).next_o + (__builtin_args_info(0) < 4 ? 4 - __builtin_args_info(0) : 0); \
        (AP).next_stack = (long *)__builtin_next_arg(LASTARG); \
    })

struct xwriter {
    char p0[0x10];
    char env[1];
};

void xml_verror(void *env, const char *fmt, va_list ap) __asm__("FUN_0807f3a0") __attribute__((noreturn));

void xml_error(struct xwriter *w, const char *fmt, ...) __asm__("FUN_08080400") __attribute__((noreturn));

void xml_error(struct xwriter *w, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    xml_verror(w->env, fmt, ap);
}
