/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nv_channel {
    char pad0[64];
    int put;
    volatile unsigned int get;
};

struct nv_fifo {
    int x0;
    int x4;
    nv_channel *ch;
    int cur;
    int max;
    int put;
    int free;
    unsigned int *buf;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_wait(nv_fifo *f, int n)
{
    n++;
    while (f->free < n) {
        unsigned int get = f->ch->get >> 2;
        if (f->cur >= (int)get) {
            f->free = f->max - f->put;
            if (f->free >= n)
                break;
            f->buf[f->put++] = 0x20000000;
            if (get == 0) {
                if (f->cur == 0)
                    f->ch->put = 4;
                do
                    get = f->ch->get >> 2;
                while (get == 0);
            }
            f->ch->put = 0;
            f->cur = 0;
            f->put = 0;
            f->free = get - 1;
        } else
            f->free = get - f->put - 1;
    }
}

void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
void nv_fifo_kick(nv_fifo *f)
{
    int put = f->put;
    if (put != f->cur) {
        f->cur = put;
        f->ch->put = put << 2;
    }
}
