/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp {
    struct rawlp *self;
    char name[20];
    void *cb;
    void *ctx;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");

int rawlp_Open(struct rawlp *h, const char *name, void *cb, void *ctx) __asm__("FUN_080aeb34");

int rawlp_Open(struct rawlp *h, const char *name, void *cb, void *ctx)
{
    if (!h)
        return 4;
    if (!name)
        return 4;
    if (!cb)
        return 4;
    if (h != h->self)
        return 3;
    h->cb = cb;
    h->ctx = ctx;
    StarRec_PAL_strcpy(h->name, name);
    return 0;
}
