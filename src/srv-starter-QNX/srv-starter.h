#include <stdio.h>
#include <sys/types.h>

typedef struct {
    int priority;
    int observe;
    unsigned verbose;
    int debug;
    int status;
    FILE *dbg;
    FILE *err;
} config_t;

extern config_t config __asm__("d_0804e0bc");

void utils_debug(const char *fmt, ...) __asm__("FUN_080421b0");
void utils_error(int severity, const char *fmt, ...) __asm__("FUN_08042294");
void utils_trace(int level, int event, const char *s);
void utils_blockSignal(int sig, int block);
void utils_chdir(const char *dir);
void utils_redirectStdio(const char *path);
void utils_daemonize(void);
int utils_fileExists(const char *path);
void utils_setPriority(int priority);
