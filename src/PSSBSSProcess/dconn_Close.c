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

int dproto_Close(void *h) __asm__("FUN_080ae552");
int dconn_Close(struct dconn *c) __asm__("FUN_080ae4c0");

int dconn_Close(struct dconn *c)
{
    if (!c)
        return 2;
    if (!c->open)
        return 0;
    if (dproto_Close(c->proto))
        return 1;
    c->open = 0;
    return 0;
}
