/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcssSwDl {
    char pad000[0x190];
    int (*onReceive)(struct RcssSwDl *s, char *data);
};

int bths_putc(struct RcssSwDl *s, char c) __asm__("FUN_08101018");

int bths_process(struct RcssSwDl *s, char *data, int len) __asm__("FUN_08101844");

int bths_process(struct RcssSwDl *s, char *data, int len)
{
    int c;

    data[len] = 0;
    c = s->onReceive(s, data);
    if (c != 10 && bths_putc(s, c) == 0)
        return -1;
    return 0;
}
