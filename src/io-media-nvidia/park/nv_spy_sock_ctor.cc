/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvVBase {
    void *vptr;
};

struct NvSpySock {
    void *vptr;
    int refs;
    int fd;
    int x12[4];
    NvVBase vb;
};

#define VB_OFFSET(v) (((int *)(v))[-6])

void nv_spy_sock_ctor(NvSpySock *p) __asm__("FUN_0816d9e0");
void nv_spy_sock_ctor(NvSpySock *p)
{
    NvVBase *vb = &p->vb;
    void **vtt = (void **)0x082b6370;
    p->vb.vptr = (void *)0x082a689c;
    void *v = vtt[0];
    p->vb.vptr = v;
    void *x = vtt[1];
    vtt -= 4;
    *(void **)((char *)vb + VB_OFFSET(v)) = x;
    v = vtt[0];
    p->vptr = v;
    *(int *)((char *)p + VB_OFFSET(v)) = (int)vtt[1];
    p->refs = 1;
    p->vptr = (void *)0x082b6090;
    p->vb.vptr = (void *)0x082b6270;
    p->fd = -1;
}
