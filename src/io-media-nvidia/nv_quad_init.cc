/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct nv_quad {
    int a;
    int b;
    int c;
    int d;
};

void nv_quad_init(struct nv_quad *q) __asm__("FUN_0804f8c8");

void nv_quad_init(struct nv_quad *q)
{
    q->a = 0;
    q->b = 0;
    q->c = 1;
    q->d = 0;
}
