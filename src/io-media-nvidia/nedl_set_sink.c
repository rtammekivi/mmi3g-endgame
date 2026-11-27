/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_cmd_set_sink(void *self, struct nedl_msg *m) __asm__("FUN_0809c9a0");

#define F(s, o) (*(int *)((char *)(s) + (o)))

int nedl_cmd_set_sink(void *self, struct nedl_msg *m)
{
    F(self, 0x374) = m->arg[0];
    return 0;
}
