typedef struct {
    char pad[16];
    int f16;
    char pad2[8];
    int a[3];
    int f40;
} Rd;

int mask_a(int n);

int check_size(Rd *c, int len)
{
    int ret = 0, n, i, l = len;

    if (c->f16 != 11)
        l = mask_a(c->f16);
    n = c->a[0];
    for (i = 1; i <= 2 && c->a[i] != 0; i++)
        n *= c->a[i];
    if (l * n != c->f40)
        ret = 0x30d;
    return ret;
}
