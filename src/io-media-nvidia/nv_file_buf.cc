/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct NvFileBuf {
    unsigned count;
    unsigned off;
    char *buf;
    int eof;
};

void nv_file_buf_ctor(NvFileBuf *b, unsigned n) __asm__("FUN_081715c0");
void nv_file_buf_ctor(NvFileBuf *b, unsigned n)
{
    b->count = 0;
    b->off = 0;
    b->eof = 0;
    b->buf = new char[n];
}

void nv_file_buf_ctor2(NvFileBuf *b, unsigned n) __asm__("FUN_08171600");
void nv_file_buf_ctor2(NvFileBuf *b, unsigned n)
{
    b->count = 0;
    b->off = 0;
    b->eof = 0;
    b->buf = new char[n];
}

void nv_file_buf_dtor(NvFileBuf *b)
{
    if (b->buf)
        delete[] b->buf;
}

void nv_file_buf_dtor2(NvFileBuf *b) __asm__("FUN_08171680");
void nv_file_buf_dtor2(NvFileBuf *b)
{
    if (b->buf)
        delete[] b->buf;
}

int nv_file_buf_reset(NvFileBuf *b) __asm__("FUN_081716c0");
int nv_file_buf_reset(NvFileBuf *b)
{
    b->count = 0;
    b->off = 0;
    b->eof = 0;
    return 0;
}
