/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <stdio.h>

struct bths;

extern FILE *bths_xmodem_file __asm__("d_083b7d80");

int bths_send(struct bths *ctx, const char *data, int len) __asm__("FUN_08101124");

int bths_xmPut(struct bths *ctx, const char *data, int len) __asm__("FUN_081017ec");
int bths_xmPut(struct bths *ctx, const char *data, int len)
{
    if (bths_send(ctx, data, len))
        return -1;
    return len;
}

int bths_xmRead(struct bths *ctx, void *buf, int n) __asm__("FUN_08101810");
int bths_xmRead(struct bths *ctx, void *buf, int n)
{
    if (ctx == 0)
        return -1;
    if (fread(buf, 1, n, bths_xmodem_file) != n)
        return -1;
    return 0;
}
