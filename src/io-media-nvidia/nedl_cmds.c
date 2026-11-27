/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_arg18 {
    int a[18];
};

struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

int nedl_send(void *self, struct nedl_msg *m) __asm__("FUN_08098520");
int nedl_send_wait(void *self, struct nedl_msg *m) __asm__("FUN_080984c0");

int nedl_cmd23(void *self, int a) __asm__("FUN_0809a760");
int nedl_cmd24(void *self, int a) __asm__("FUN_0809a7a0");
int nedl_cmd25(void *self, int a, int b) __asm__("FUN_0809a7e0");
int nedl_cmd26(void *self, int a) __asm__("FUN_0809a820");
int nedl_cmd27(void *self, int a) __asm__("FUN_0809a860");
int nedl_cmd28(void *self, int a, int b) __asm__("FUN_0809a8a0");
int nedl_cmd29(void *self, int a, int b, int c, int d) __asm__("FUN_0809a8e0");
int nedl_cmd30(void *self) __asm__("FUN_0809a920");
int nedl_cmd31(void *self, int a) __asm__("FUN_0809a960");
int nedl_cmd32(void *self, const struct nedl_arg18 *p) __asm__("FUN_0809a9a0");
int nedl_cmd33(void *self) __asm__("FUN_0809a9e0");
int nedl_cmd34(void *self) __asm__("FUN_0809aa20");
int nedl_cmd35(void *self, int a) __asm__("FUN_0809aa60");
int nedl_cmd36(void *self, int a, int b, int c, int d) __asm__("FUN_0809aaa0");
int nedl_cmd37(void *self, int a, int b) __asm__("FUN_0809aae0");
int nedl_cmd38(void *self, int a, int b) __asm__("FUN_0809ab20");
int nedl_cmd39(void *self, int a, int b) __asm__("FUN_0809ab60");

int nedl_cmd23(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 23;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd24(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 24;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd25(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 25;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send_wait(self, &m);
}

int nedl_cmd26(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 26;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd27(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 27;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd28(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 28;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send(self, &m);
}

int nedl_cmd29(void *self, int a, int b, int c, int d)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 29;
    m.arg[0] = a;
    m.arg[1] = b;
    m.arg[2] = c;
    m.arg[3] = d;
    return nedl_send(self, &m);
}

int nedl_cmd30(void *self)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 30;
    return nedl_send(self, &m);
}

int nedl_cmd31(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 31;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd32(void *self, const struct nedl_arg18 *p)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 32;
    *(struct nedl_arg18 *)m.arg = *p;
    return nedl_send(self, &m);
}

int nedl_cmd33(void *self)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 33;
    return nedl_send(self, &m);
}

int nedl_cmd34(void *self)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 34;
    return nedl_send(self, &m);
}

int nedl_cmd35(void *self, int a)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 35;
    m.arg[0] = a;
    return nedl_send(self, &m);
}

int nedl_cmd36(void *self, int a, int b, int c, int d)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 36;
    m.arg[0] = a;
    m.arg[1] = b;
    m.arg[2] = c;
    m.arg[3] = d;
    return nedl_send_wait(self, &m);
}

int nedl_cmd37(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 37;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send(self, &m);
}

int nedl_cmd38(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 38;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send(self, &m);
}

int nedl_cmd39(void *self, int a, int b)
{
    struct nedl_msg m;
    m.sync = 0;
    m.result = 0;
    m.cmd = 39;
    m.arg[0] = a;
    m.arg[1] = b;
    return nedl_send_wait(self, &m);
}

int nedl_stub2(void *self)
{
    return 2;
}
