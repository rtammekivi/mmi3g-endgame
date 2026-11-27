/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 _ZdlPv=0x08045420 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern char dvd_static_obj __asm__("FUN_0838136c");
extern char vt_8c40 __asm__("d_082a8c40");
extern char vt_8c2c __asm__("d_082a8c2c");
extern char vt_8c18 __asm__("d_082a8c18");

void _ZdaPv(void *p);
void _ZdlPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
void dvd_css_dtor(void *o) __asm__("FUN_080c7340");
void dvd_css_dtor_del(void *o) __asm__("FUN_080c74c0");
int dvd_dev_close(void *o) __asm__("FUN_080c82e0");

void dvd_trace_tcf(void) __asm__("FUN_080ca460");
void dvd_mutex_tcf(void) __asm__("FUN_080ca4a0");
void dvd_static_tcf(void) __asm__("FUN_080ca4c0");
void t_080ca4e0(char *p) __asm__("FUN_080ca4e0");
void t_080ca500(char *p) __asm__("FUN_080ca500");
int t_080ca520(char *p) __asm__("FUN_080ca520");
void d_080ca540(void **p) __asm__("FUN_080ca540");
void d_080ca560(void **p) __asm__("FUN_080ca560");
void d_080ca580(void **p) __asm__("FUN_080ca580");
void d_080ca5a0(void **p) __asm__("FUN_080ca5a0");
void d_080ca5c0(void **p) __asm__("FUN_080ca5c0");
void d_080ca5e0(void **p) __asm__("FUN_080ca5e0");

void dvd_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void dvd_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void dvd_static_tcf(void)
{
    dvd_css_dtor(&dvd_static_obj);
}

void t_080ca4e0(char *p)
{
    dvd_css_dtor(p - 4);
}

void t_080ca500(char *p)
{
    dvd_css_dtor_del(p - 4);
}

int t_080ca520(char *p)
{
    return dvd_dev_close(p - 4);
}

void d_080ca540(void **p)
{
    *p = &vt_8c40;
}

void d_080ca560(void **p)
{
    *p = &vt_8c40;
    _ZdlPv(p);
}

void d_080ca580(void **p)
{
    *p = &vt_8c2c;
}

void d_080ca5a0(void **p)
{
    *p = &vt_8c2c;
    _ZdlPv(p);
}

void d_080ca5c0(void **p)
{
    *p = &vt_8c18;
}

void d_080ca5e0(void **p)
{
    *p = &vt_8c18;
    _ZdlPv(p);
}
