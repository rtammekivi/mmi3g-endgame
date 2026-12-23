int bstr_swap(void *h, char *p, int n, int size) __asm__("FUN_00017ca4");

int bstr_swap(void *h, char *p, int n, int size)
{
    int rc = 0;
    int i;
    char a, b, c, d;

    if (p == 0)
        rc = 2;
    else if (h == 0)
        rc = 1;
    else if (size == 4) {
        char *q;

        i = 0;
        if (rc < n) {
            q = p;
            do {
                a = q[0];
                b = q[1];
                c = q[2];
                d = q[3];
                q[0] = d;
                q[1] = c;
                q[2] = b;
                q[3] = a;
                q += 4;
                i += 4;
            } while (i < n);
        }
    } else if (size == 2) {
        char *q;

        i = 0;
        if (rc < n) {
            q = p;
            do {
                a = q[0];
                b = q[1];
                q[0] = b;
                q[1] = a;
                q += 2;
                i += 2;
            } while (i < n);
        }
    } else
        rc = 12;
    return rc;
}
