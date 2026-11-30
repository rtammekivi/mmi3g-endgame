/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp {
    struct rawlp *self;
};

int rawlp_Receive(struct rawlp *h) __asm__("FUN_080aeba8");

int rawlp_Receive(struct rawlp *h)
{
    if (!h)
        return 4;
    if (h != h->self)
        return 3;
    return 0;
}
