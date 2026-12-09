int null_check(void *p)
{
    int ret = 0;

    if (p == 0)
        ret = 0x102;
    return ret;
}
