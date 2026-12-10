extern void vgiRefRelease(void *o);

typedef struct VGIPending {
    int unk00[3];
    int d[64];
    int c[64];
    int a[64];
    int b[64];
} VGIPending;

int vgiPathDataFlush(VGIPending *p)
{
    int any = 0;
    int i;

    for (i = 0; i <= 63; i++) {
        if (p->a[i] != 0) {
            any = 1;
            vgiRefRelease((void *)p->d[i]);
            p->d[i] = 0;
            p->a[i] = 0;
        }
        if (p->b[i] != 0) {
            any = 1;
            vgiRefRelease((void *)p->c[i]);
            p->c[i] = 0;
            p->b[i] = 0;
        }
    }
    return any;
}

void vgiPendingFlush(void *ptr)
{
    VGIPending *p = ptr;
    int i;
    int any = 0;

    for (i = 0; i <= 63; i++) {
        if (p->a[i] != 0) {
            any = 1;
            break;
        }
    }
    if (any) {
        for (i = 0; i <= 63; i++) {
            if (p->b[i] != 0)
                vgiRefRelease((void *)p->c[i]);
            p->c[i] = p->d[i];
            p->b[i] = p->a[i];
            p->d[i] = 0;
            p->a[i] = 0;
        }
    }
}
