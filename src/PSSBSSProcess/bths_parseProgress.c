/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <string.h>

struct bths {
    char pad0[0xf4];
    int progress;
};

extern const char bths_prompt[] __asm__("s_082efe18");
extern const char bths_ok[] __asm__("d_082efe20");
extern const char bths_error[] __asm__("s_082efe24");

static __inline__ int bths_atoi(const char *s)
{
    int i = 0;
    int n = 0;
    int c;

    while (s[i] != 0) {
        c = s[i];
        if (c == '\n' || c == '\r')
            break;
        if ((unsigned char)(s[i] - '0') > 9)
            return -1;
        i++;
        n = n * 10 + c - '0';
    }
    return n;
}

int bths_parseProgress(struct bths *ctx, const char *s) __asm__("FUN_08101ae0");

int bths_parseProgress(struct bths *ctx, const char *s)
{
    int n;

    if (strncmp(s, bths_prompt, 5) == 0)
        return 0;
    if (strncmp(s, bths_ok, 2) == 0)
        return 1;
    if (strncmp(s, bths_error, 5) == 0)
        return 2;
    n = bths_atoi(s);
    __asm__ volatile ("" : : "r" (n));
    if ((unsigned int)(n - 1) > 99)
        return 10;
    ctx->progress = n;
    return 7;
}
