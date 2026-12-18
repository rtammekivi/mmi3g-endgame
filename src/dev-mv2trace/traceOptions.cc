extern "C" {
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned int n);
int sscanf(const char *s, const char *fmt, ...);
extern int _argc;
extern char **_argv;
}

struct TraceOptions {
    int nobreak;
    int memtrace;
    int dsitrace;
};

extern TraceOptions *cur08045ff8 __asm__("d_080504a8");
extern TraceOptions def08045ff8 __asm__("d_0805049c");

TraceOptions *traceOptions() __asm__("FUN_08045ff8");

TraceOptions *traceOptions()
{
    TraceOptions *o = cur08045ff8;
    if (!o) {
        cur08045ff8 = &def08045ff8;
        o = &def08045ff8;
        char **argv = _argv;
        o->nobreak = 1;
        o->memtrace = 1;
        o->dsitrace = 0;
        for (int i = 0; (i < _argc) & (argv != 0) && argv[i]; i++) {
            if (strcmp(argv[i], "--nobreak") == 0) {
                o->nobreak = 0;
            } else if (strncmp(argv[i], "--memtrace=", 11) == 0) {
                unsigned int m = 0;
                if (sscanf(argv[i] + 11, "%u", &m) == 1 && m <= 7) {
                    if (m)
                        m |= 1;
                    o->memtrace = m;
                }
            } else if (strncmp(argv[i], "--dsitrace=", 11) == 0) {
                unsigned int d = 0;
                if (sscanf(argv[i] + 11, "%u", &d) == 1 && d <= 7)
                    o->dsitrace = d;
            }
        }
    }
    return o;
}
