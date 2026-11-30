/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssPbapSession {
    int id;
    int f4;
    int f8;
    void *f12;
    void *f16;
};

int BssPbap_SessionInvalid(void *inst, struct BssPbapSession *s, int id) __asm__("FUN_081bc380");

int BssPbap_SessionInvalid(void *inst, struct BssPbapSession *s, int id)
{
    int ret = 0;

    if (id != s->id || !s->f12 || !s->f16)
        ret = 1;
    return ret;
}
