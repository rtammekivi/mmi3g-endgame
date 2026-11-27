/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_rect {
    int a[4];
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_send(void *self, struct nedl_msg *m) __asm__("FUN_08098520");

int nedl_cmd7(void *self, int a, const struct nedl_rect *r) __asm__("FUN_08098e60");
int nedl_cmd8(void *self, int a, const struct nedl_rect *r) __asm__("FUN_08098ea0");

int nedl_cmd7(void *self, int a, const struct nedl_rect *r)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 7;
    m.arg[0] = a;
    *(struct nedl_rect *)&m.arg[1] = *r;
    return nedl_send(self, &m);
}

int nedl_cmd8(void *self, int a, const struct nedl_rect *r)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 8;
    m.arg[0] = a;
    *(struct nedl_rect *)&m.arg[1] = *r;
    return nedl_send(self, &m);
}
