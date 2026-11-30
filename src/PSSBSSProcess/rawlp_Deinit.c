/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp {
    struct rawlp *self;
};

int rawlp_Deinit(struct rawlp *h) __asm__("FUN_080aeb12");

int rawlp_Deinit(struct rawlp *h)
{
    if (!h)
        return 4;
    if (h != h->self)
        return 3;
    h->self = 0;
    return 0;
}
