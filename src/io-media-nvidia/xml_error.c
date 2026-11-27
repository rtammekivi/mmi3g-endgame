/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: __get_errno_ptr=0x08045684 strerror=0x080450b4 vsnprintf=0x08045348 siglongjmp=0x08045324 */
typedef struct {
    long *next_o;
    long *next_o_limit;
    float *next_fp;
    float *next_fp_limit;
    long *next_stack;
} va_list;

struct mbuf {
    char *data;
    int len;
    int max;
};

int *__get_errno_ptr(void);
char *strerror(int err);
int vsnprintf(char *buf, unsigned n, const char *fmt, va_list ap);
void siglongjmp(void *env, int val);
struct mbuf *mbuf_new(int size) __asm__("FUN_0807eea0");

void xml_verror(void *env, const char *fmt, va_list ap) __asm__("FUN_0807f3a0");

#define xml_msgbuf (*(struct mbuf **)0x08380978)
#define xml_error_handler (*(void (**)(const char *))0x08380988)

void xml_verror(void *env, const char *fmt, va_list ap)
{
    int err = *__get_errno_ptr();
    const char *msg;

    if (fmt == 0)
        fmt = strerror(err);
    if (xml_msgbuf || (xml_msgbuf = mbuf_new(200)) != 0) {
        vsnprintf(xml_msgbuf->data, xml_msgbuf->max, fmt, ap);
        msg = xml_msgbuf->data;
    } else
        msg = fmt;
    if (xml_error_handler) {
        *__get_errno_ptr() = err;
        xml_error_handler(msg);
    }
    *__get_errno_ptr() = err;
    siglongjmp(env, -1);
}
