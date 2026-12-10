static int tef_get(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00014f94");
static int tef_put(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015644");

typedef struct Q2 {
    char **p;
    int type;
} Q2;

typedef struct Q33 {
    char **p1;
    int t2;
    char **p2;
    int t1;
} Q33;

int StarRecTEF_GetTEFData(int a, int b, int c, int d, int e)
{
    return tef_get(a, b, c, d, e, 0, 0, 0);
}

int StarRecTEF_GetTEFData2(int a, int b, int c, const char **out)
{
    Q2 q;
    int rc = tef_get(a, b, c, (int)&q.type, (int)&q, 0, 0, 1);

    if (rc == 0)
        *out = q.type == 1 ? *q.p : "";
    return rc;
}

int StarRecTEF_SetTEFData(int a, int b, int c, int d, int e)
{
    return tef_put(a, b, c, d, e, 0, 0, 0);
}

int StarRecTEF_SetTEFData2(int a, int b, int c, int d)
{
    int v = d;

    return tef_put(a, b, c, 1, (int)&v, 0, 0, 1);
}

int StarRecTEF_GetTEF33Data(int a, int b, int c, int d, int e, int f, int g)
{
    return tef_get(a, b, c, d, e, f, g, 0);
}

int StarRecTEF_GetTEF33Data2(int a, int b, int c, const char **o1, const char **o2)
{
    Q33 q;
    const char **oo = o2;
    int rc = tef_get(a, b, c, (int)&q.t1, (int)&q.p1, (int)&q.t2, (int)&q.p2, 1);

    if (rc == 0) {
        *o1 = q.t1 == 1 ? *q.p1 : "";
        *oo = q.t2 == 1 ? *q.p2 : "";
    }
    return rc;
}

int StarRecTEF_SetTEF33Data(int a, int b, int c, int d, int e, int f, int g)
{
    return tef_put(a, b, c, d, e, f, g, 0);
}

int StarRecTEF_SetTEF33Data2(int a, int b, int c, int d, int e)
{
    int v[2];

    v[0] = d;
    v[1] = e;
    return tef_put(a, b, c, 1, (int)&v[0], 1, (int)&v[1], 1);
}
