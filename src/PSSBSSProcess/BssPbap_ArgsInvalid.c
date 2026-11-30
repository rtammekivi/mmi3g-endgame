/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int BssPbap_ArgsInvalid(void *a, void *b) __asm__("FUN_081bc368");

int BssPbap_ArgsInvalid(void *a, void *b)
{
    int ret = 1;

    if (a)
        ret = !b;
    return ret;
}
