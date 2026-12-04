/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fforce-addr */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_send_wait(void *self, struct nedl_msg *m) __asm__("FUN_080984c0");

int nedl_cmd22(void *self, int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_0809a6a0");

int nedl_cmd22(void *self, int a, int b, int c, int d, int e, int f, int g, int h)
{
    struct nedl_msg m;
    m.cmd = 22;
    m.sync = 0;
    m.result = 0;
    m.arg[0] = a;
    m.arg[1] = b;
    m.arg[2] = c;
    m.arg[3] = d;
    m.arg[4] = e;
    m.arg[5] = f;
    m.arg[6] = g;
    m.arg[7] = h;
    m.arg[8] = 0;
    m.arg[9] = 0;
    return nedl_send_wait(self, &m);
}
