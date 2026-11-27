/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct nv_handle {
    int h;
};

void nv_noop2(int a, int b) __asm__("FUN_0804fc44");
void nv_noop1(int a) __asm__("FUN_0804fc50");
void nv_handle_init(struct nv_handle *h) __asm__("FUN_0804fc5a");

void nv_noop2(int a, int b)
{
}

void nv_noop1(int a)
{
}

void nv_handle_init(struct nv_handle *h)
{
    h->h = 0;
}
