/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp {
    struct rawlp *self;
};

int rawlp_Write(struct rawlp *h, void *arg) __asm__("FUN_080aeb86");

int rawlp_Write(struct rawlp *h, void *arg)
{
    if (!h)
        return 4;
    if (!arg)
        return 4;
    if (h != h->self)
        return 3;
    return 0;
}
