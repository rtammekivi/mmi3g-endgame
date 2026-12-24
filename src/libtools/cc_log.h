extern int log_level __attribute__((visibility("hidden")));
extern long long (*log_clock)(void) __attribute__((visibility("hidden")));
extern const char log_format[] __attribute__((visibility("hidden")));
extern int StarRec_PAL_sprintf(char *s, const char *f, ...);
extern void ring_put(const char *s) __asm__("FUN_00029ae4") __attribute__((visibility("hidden")));

#define CC_LOG_BUFFERS \
    char msg[400]; \
    char line[500]

#define CC_LOG(level, ...) \
    if (log_level != 0 && log_level >= (level)) { \
        long long now = log_clock(); \
        int sec = now / 1000000; \
        \
        StarRec_PAL_sprintf(msg, __VA_ARGS__); \
        StarRec_PAL_sprintf(line, log_format, level, sec, (int)(now - sec * 1000000LL), msg); \
        ring_put(line); \
    }
