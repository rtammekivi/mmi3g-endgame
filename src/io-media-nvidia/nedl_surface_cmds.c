/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

void nedl_reset_b(void *self) __asm__("FUN_0809d280");

int nedl_cmd_reset_228(void *self, struct nedl_msg *m) __asm__("FUN_0809c700");
int nedl_cmd_nop_c720(void *self, struct nedl_msg *m) __asm__("FUN_0809c720");
int nedl_cmd_set_224(void *self, struct nedl_msg *m) __asm__("FUN_0809c740");
int nedl_cmd_query_4(void *self, struct nedl_msg *m) __asm__("FUN_0809c760");
int nedl_cmd_set_370(void *self, struct nedl_msg *m) __asm__("FUN_0809c780");

#define F(s, o) (*(int *)((char *)(s) + (o)))

int nedl_cmd_reset_228(void *self, struct nedl_msg *m)
{
    F(self, 0x228) = 0;
    nedl_reset_b(self);
    return 0;
}

int nedl_cmd_nop_c720(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_set_224(void *self, struct nedl_msg *m)
{
    F(self, 0x224) = m->arg[1];
    return 0;
}

int nedl_cmd_query_4(void *self, struct nedl_msg *m)
{
    *(int *)m->arg[0] = 4;
    return 0;
}

int nedl_cmd_set_370(void *self, struct nedl_msg *m)
{
    F(self, 0x370) = m->arg[0];
    return 0;
}
