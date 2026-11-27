/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FrMsg {
    int type;
    int arg;
    char pad[0x114 - 8];
};

void fr_msg_init(FrMsg *m, int type) __asm__("FUN_081a0d20");
int fr_msg_send(void *p, FrMsg *m) __asm__("FUN_081a0d80");
int fr_msg_post(void *p, int a, int b, int c) __asm__("FUN_081a0a00");

int fr_msg_cmd0(void *p, int arg) __asm__("FUN_081a0900");
int fr_msg_cmd0(void *p, int arg)
{
    FrMsg m;
    fr_msg_init(&m, 0);
    m.arg = arg;
    return fr_msg_send(p, &m);
}

int fr_msg_cmd1(void *p) __asm__("FUN_081a0940");
int fr_msg_cmd1(void *p)
{
    FrMsg m;
    fr_msg_init(&m, 1);
    return fr_msg_send(p, &m);
}

int fr_msg_cmd2(void *p) __asm__("FUN_081a0980");
int fr_msg_cmd2(void *p)
{
    FrMsg m;
    fr_msg_init(&m, 2);
    return fr_msg_send(p, &m);
}

int fr_msg_post_all(void *p, int a)
{
    return fr_msg_post(p, a, 0, -1);
}
