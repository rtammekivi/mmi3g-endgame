typedef struct {
    char pad[16];
    int f16;
    char pad2[8];
    int a[3];
} Rd;

int check_params(Rd *c, int a, int b);

int check_fields(Rd *c, int k, int m)
{
    int ret, i;

    ret = check_params(c, 0, 0);
    if (ret == 0) {
        if ((c->f16 != k) & (c->f16 != m))
            ret = 0x301;
        else if (c->a[0] == 0)
            ret = 0x30d;
        else
            for (i = 1; i <= 2; i++)
                if (c->a[i] != 0) {
                    ret = 0x30d;
                    i = 3;
                }
    }
    return ret;
}
