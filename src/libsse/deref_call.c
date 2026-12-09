extern int fn_24db4(void *p) __asm__("FUN_00024db4");

int deref_call(void **p)
{
    int ret = 0x101;

    if (p != 0)
        ret = fn_24db4(*p);
    return ret;
}
