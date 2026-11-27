/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
struct nedl_pair {
    int a[2];
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_send(void *self, struct nedl_msg *m) __asm__("FUN_08098520");
void *memcpy(void *, const void *, unsigned int);

int nedl_cmd20(void *self, int a, const struct nedl_pair *p) __asm__("FUN_0809a600");
int nedl_cmd21(void *self, int a, const void *p) __asm__("FUN_0809a640");

int nedl_cmd20(void *self, int a, const struct nedl_pair *p)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 20;
    m.arg[0] = a;
    *(struct nedl_pair *)&m.arg[1] = *p;
    return nedl_send(self, &m);
}

int nedl_cmd21(void *self, int a, const void *p)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 21;
    m.arg[0] = a;
    memcpy(&m.arg[1], p, 48);
    return nedl_send(self, &m);
}
