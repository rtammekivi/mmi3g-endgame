/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_send(void *self, nedl_msg *m) __asm__("FUN_08098520");

int nedl_cmd9(void *self, int a, float b, float c, float d, float e) __asm__("FUN_08098ee0");

int nedl_cmd9(void *self, int a, float b, float c, float d, float e)
{
    struct nedl_msg m;
    struct c9 { int a; float b, c, d, e; } *p = (struct c9 *)m.arg;
    m.sync = 0;
    m.result = 0;
    m.cmd = 9;
    p->a = a;
    p->b = b;
    p->c = c;
    p->d = d;
    p->e = e;
    return nedl_send(self, &m);
}
