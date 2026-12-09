typedef struct {
    char pad[68];
    int f68;
    char pad2[168];
    int f240;
    int f244;
} Cfg;

int check_params(Cfg *c, int a, int b)
{
    int ret = 0;

    if (c == 0)
        ret = 0x101;
    else if (c->f240 != 0)
        ret = c->f240;
    else if (c->f68 != b || c->f244 != a)
        ret = 0x30f;
    return ret;
}
