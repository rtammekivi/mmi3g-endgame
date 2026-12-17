/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

typedef void (*AmxTraceFn)(const char *mod, int level, const char *tag, unsigned int n, const char *what,
                           const char *name, int x);

extern const char str_CH[] __asm__("d_08172720");
extern const char str_AMX[] __asm__("s_08172724");
extern const char str_ML[] __asm__("d_0817272c");

void AudioMatrix_TraceCount(struct AmxMatrix *m, const char *name, AmxTraceFn cb, unsigned int *cnt) __asm__("FUN_080f34ac");

void AudioMatrix_TraceCount(struct AmxMatrix *m, const char *name, AmxTraceFn cb, unsigned int *cnt)
{
    unsigned int n;

    if (m == 0)
        return;
    if (name == 0)
        return;
    if (*name == 0)
        return;
    if (cb == 0)
        return;
    if (m->f56 == 0)
        return;
    n = *cnt + 1;
    *cnt = n;
    if (n == 0)
        return;
    if (n % m->f56 == 0)
        cb(str_AMX, 0, str_ML, n, str_CH, name, 0);
}
