/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

struct NvRefObj;
struct NvRefObjVt {
    void *v[3];
    void (*del)(NvRefObj *o);
};
struct NvRefImpl {
    int x0;
    unsigned long count;
};
struct NvRefObj {
    NvRefObjVt *vt;
    NvRefImpl impl;
};

unsigned long media_release(NvRefObj *o) __asm__("FUN_080d09c0");
unsigned long media_release(NvRefObj *o)
{
    NvRefImpl *i = &o->impl;
    unsigned long r = --i->count;
    if (r == 0)
        if (o)
            o->vt->del(o);
    return r;
}

int t_080d0300(char *p, int a, int b, int c) __asm__("FUN_080d0300");
int t_080d04e0(char *p, int a, int b, int c) __asm__("FUN_080d04e0");

unsigned long th_080d0a00(char *p) __asm__("FUN_080d0a00");
unsigned long th_080d0a00(char *p)
{
    return media_release((NvRefObj *)(p + *(int *)(*(char **)p - 16)));
}

int th_080d0a20(char *p, int a, int b, int c) __asm__("FUN_080d0a20");
int th_080d0a20(char *p, int a, int b, int c)
{
    return t_080d0300(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_080d0a40(char *p, int a, int b, int c) __asm__("FUN_080d0a40");
int th_080d0a40(char *p, int a, int b, int c)
{
    return t_080d0300(p - 4, a, b, c);
}

int th_080d0a60(char *p, int a, int b, int c) __asm__("FUN_080d0a60");
int th_080d0a60(char *p, int a, int b, int c)
{
    return t_080d04e0(p + *(int *)(*(char **)p - 20), a, b, c);
}

int th_080d0a80(char *p, int a, int b, int c) __asm__("FUN_080d0a80");
int th_080d0a80(char *p, int a, int b, int c)
{
    return t_080d04e0(p - 4, a, b, c);
}

void handle_dtor(void **p) __asm__("FUN_080d0aa0");
void handle_dtor(void **p)
{
    *p = (void *)0x082a689c;
}

void handle_ddtor(void **p) __asm__("FUN_080d0ac0");
void handle_ddtor(void **p)
{
    *p = (void *)0x082a689c;
    _ZdlPv(p);
}
