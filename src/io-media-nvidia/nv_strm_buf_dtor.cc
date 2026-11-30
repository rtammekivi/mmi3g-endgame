/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
extern "C" void _ZdaPv(void *p);
extern "C" void _ZdlPv(void *p);

struct fn_strm_buf {
    void *vt;
    int pad[7];
    char *data;
};

void fn_strm_buf_dtor1(fn_strm_buf *p) __asm__("FUN_08182a00");
void fn_strm_buf_dtor1(fn_strm_buf *p)
{
    p->vt = (void *)0x082b82b8;
    if (p->data)
        _ZdaPv(p->data);
    p->vt = (void *)0x082b836c;
}

void fn_strm_buf_dtor2(fn_strm_buf *p) __asm__("FUN_08182a40");
void fn_strm_buf_dtor2(fn_strm_buf *p)
{
    p->vt = (void *)0x082b82b8;
    if (p->data)
        _ZdaPv(p->data);
    p->vt = (void *)0x082b836c;
}

void fn_strm_buf_ddtor(fn_strm_buf *p)
{
    p->vt = (void *)0x082b82b8;
    if (p->data)
        _ZdaPv(p->data);
    p->vt = (void *)0x082b836c;
    _ZdlPv(p);
}
