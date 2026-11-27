/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SermuxFrame {
    int state;
    int f4;
    unsigned char buf[0xbc];
    unsigned char *wp;
};

void Sermux_ResetFrame(struct SermuxFrame *f) __asm__("FUN_0815ce28");

void Sermux_ResetFrame(struct SermuxFrame *f)
{
    f->state = 0;
    f->f4 = 0;
    f->wp = f->buf;
}
