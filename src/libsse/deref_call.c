int clear_vec2(void *p);

int deref_call(void **p)
{
    int ret = 0x101;

    if (p != 0)
        ret = clear_vec2(*p);
    return ret;
}
