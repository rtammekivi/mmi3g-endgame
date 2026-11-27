/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvtiAtapiRef {
    const void *vt;
    int ref;
};

struct NvtiAtapiQnx {
    const void *vt;
    NvtiAtapiRef r;
    int fd;
    char pad[0xfc - 16 + 24];
    int a;
    int b;
    int c;
};

void nvti_atapi_ctor(NvtiAtapiQnx *p) __asm__("FUN_0817c280");
void nvti_atapi_ctor(NvtiAtapiQnx *p)
{
    NvtiAtapiRef *r = &p->r;
    const void *const *vtt = (const void *const *)0x082b7860;
    r->vt = (const void *)0x082a689c;
    p->vt = (const void *)0x082b7ea4;
    const void *v0 = vtt[0];
    r->vt = v0;
    int off = ((const int *)((const char *)v0 - 64))[10];
    *(int *)((char *)r + off) = (int)vtt[1];
    r->ref = 1;
    const char *vt = (const char *)0x082b7804;
    p->vt = vt;
    r->vt = vt + 72;
    p->fd = -1;
    p->a = 0;
    p->b = 0;
    p->c = 0;
}
