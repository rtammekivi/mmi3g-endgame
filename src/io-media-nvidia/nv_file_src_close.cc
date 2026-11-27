/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: fclose=0x08045990 */
extern "C" int fclose(void *fp);

struct NvFileSrc {
    char x0[0x88];
    void *fp;
    char x8c[0xa8 - 0x8c];
    char q[4];
};

int nv_queue_destroy(void *q) __asm__("FUN_08106ba0");

int nv_file_src_close(NvFileSrc *s) __asm__("FUN_080f53a0");
int nv_file_src_close(NvFileSrc *s)
{
    nv_queue_destroy(s->q);
    void **pp = &s->fp;
    if (__builtin_expect(*pp != 0, 0)) {
        fclose(*pp);
        *pp = 0;
    }
    return 0;
}
