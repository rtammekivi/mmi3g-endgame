/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: malloc=0x08045300 memcpy=0x0804524c free=0x08045e64 */
void *malloc(unsigned);
void *memcpy(void *, const void *, unsigned);
void free(void *);

struct mpa_meta {
    int pad0[2];
    void *buf;
    void *a[100];
    void *c[300];
    int b[100];
    int pad1[8];
    int count;
};

void *FUN_08090860(const void *src, int n)
{
    void *p = malloc(n);

    if (!p)
        return 0;
    memcpy(p, src, n - 1);
    return p;
}

void FUN_080908c0(struct mpa_meta *m)
{
    int i;

    if (!m)
        return;
    free(m->buf);
    for (i = 0; i < ((int *)m)[503]; i++) {
        free(m->a[i]);
        if (m->b[i])
            free(m->c[i]);
    }
    free(m);
}
