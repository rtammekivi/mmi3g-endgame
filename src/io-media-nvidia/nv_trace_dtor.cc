/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZdaPv=0x08045984 _Znaj=0x08044fdc strcpy=0x08044fb8 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern "C" {
void _ZdaPv(void *p);
char *strcpy(char *d, const char *s);
}
char *nv_strchr(char *s, int c) __asm__("FUN_08062db8");

void nv_trace_dtor(struct nv_trace *t) __asm__("FUN_0804fc6c");
void nv_path_squash(char *s) __asm__("FUN_0804fc94");

void nv_trace_dtor(struct nv_trace *t)
{
    if (t->buf)
        _ZdaPv(t->buf);
}

void nv_path_squash(char *s)
{
    while ((s = nv_strchr(s, '/')) != 0) {
        if (s[1] == '/')
            strcpy(s, s + 1);
        else
            s++;
    }
}
