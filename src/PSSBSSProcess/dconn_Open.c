/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto;

struct dconn {
    int open;
    int f4;
    int f8[5];
    int f28;
    int f32;
    int f36;
    int f40;
    int f44;
    int f48[2];
    int f56;
    int f60;
    int f64;
    char proto[1];
};

int dproto_Init(void *h) __asm__("FUN_080ae4f8");
int dconn_Open(struct dconn *c) __asm__("FUN_080ae478");

int dconn_Open(struct dconn *c)
{
    if (!c)
        return 2;
    if (dproto_Init(c->proto))
        return 1;
    c->f4 = 1;
    c->f28 = 0;
    c->f32 = 0;
    c->f36 = 0;
    c->f44 = 0;
    c->f56 = 0;
    c->f60 = 0;
    c->f64 = 0;
    c->open = 1;
    return 0;
}
