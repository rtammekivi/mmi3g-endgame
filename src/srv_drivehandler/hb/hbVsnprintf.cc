/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
typedef __builtin_va_list va_list;

extern "C" int vsnprintf(char *buf, unsigned size, const char *fmt, va_list ap);

void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char sourceFileOs[] __asm__("s_08077618");
int hbVsnprintf(char *buf, int size, const char *fmt, va_list ap) __asm__("FUN_080571b4");

int hbVsnprintf(char *buf, int size, const char *fmt, va_list ap)
{
    int n = 0;
    if ((buf == 0) & (size != 0))
        hbAssertFailed(298, sourceFileOs);
    else if (size) {
        n = vsnprintf(buf, size, fmt, ap);
        if (size < n)
            n = size - 1;
    }
    return n;
}
