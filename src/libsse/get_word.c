int get_word(int *p, int *out)
{
    int ret = 2;

    if (p != 0) {
        *out = *p;
        ret = 0;
    }
    return ret;
}
