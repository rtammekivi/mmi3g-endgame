/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int avrcp_differ(int a, int b)
{
    int r;

    if (a == b)
        r = 0;
    else
        r = 1;
    return r;
}
