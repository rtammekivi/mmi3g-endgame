extern "C" void __assert(const char *, const char *, unsigned, const char *);

static void (*s_hook)();
static int s_busy;

void setAssertHook(void (*hook)())
{
    s_hook = hook;
}

int navAssert(const char *expr, const char *file, const char *func, unsigned line)
{
    if (s_busy)
        return 0;
    s_busy = 1;
    if (s_hook)
        s_hook();
    __assert(expr, file, line, func);
    s_busy = 0;
    return 1;
}
