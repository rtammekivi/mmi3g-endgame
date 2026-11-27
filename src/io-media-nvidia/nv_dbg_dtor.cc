/* asmtree-cflags: -O0 -fomit-frame-pointer */
void nv_buf_owner_dtor(char *x) __asm__("FUN_0804fae8");

void nv_dbg_dtor(char *d) __asm__("FUN_0804f8ec");

void nv_dbg_dtor(char *d)
{
    nv_buf_owner_dtor(d + 12);
}
