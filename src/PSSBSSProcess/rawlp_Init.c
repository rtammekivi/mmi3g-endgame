/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct rawlp {
    struct rawlp *self;
    char name[20];
    int arg;
    int len;
    int f32;
};

int rawlp_Init(struct rawlp *h) __asm__("FUN_080aeae8");

int rawlp_Init(struct rawlp *h)
{
    register struct rawlp *p __asm__ ("r2") = h;
    __asm__ ("" : "+r" (p));
    if (!h)
        return 4;
    h->name[0] = 0;
    p->self = h;
    h->arg = 0;
    h->len = 0;
    h->f32 = 0;
    return 0;
}
