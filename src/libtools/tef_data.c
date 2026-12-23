static int tef_get(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00014f94");
static int tef_put(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("FUN_00015644");

typedef struct TEFX {
    void *scf;
    int w4;
    int mode;
    int w12[7];
    char *msg;
    int msgsize;
} TEFX;

extern const char s_none[] __asm__("s_0003e6b4") __attribute__((visibility("hidden")));
extern int StarRecSCF_GetColumnDataByName(void *scf, int b, int c);
extern const char *StarRecSCF_GetErrorMessage(void *scf);
extern char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);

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
        *out = q.type == 1 ? *q.p : s_none;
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
        *o1 = q.t1 == 1 ? *q.p1 : s_none;
        *oo = q.t2 == 1 ? *q.p2 : s_none;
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

int StarRecTEF_GetTEFExtraData(TEFX *h, int b, int c)
{
    int rc = 2;

    if (h != 0) {
        int r = StarRecSCF_GetColumnDataByName(h->scf, b, c);

        if (r == 0)
            rc = 0;
        else {
            char *dst = h->msg;

            StarRec_PAL_strncpy(dst, StarRecSCF_GetErrorMessage(h->scf), h->msgsize - 1);
            if (r == 10)
                rc = 12;
        }
    } else
        rc = 3;
    return rc;
}
