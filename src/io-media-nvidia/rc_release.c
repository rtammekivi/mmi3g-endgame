/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct rc_obj;

struct rc_vt {
    void (*v0)(struct rc_obj *);
    void (*v1)(struct rc_obj *);
    void (*v2)(struct rc_obj *);
    void (*destroy)(struct rc_obj *);
};

struct rc_count {
    int pad;
    int ref;
};

struct rc_obj {
    struct rc_vt *vt;
    struct rc_count c;
};

int rc_release(struct rc_obj *o) __asm__("FUN_080ac560");
int f_080aa080(void *o) __asm__("FUN_080aa080");
int f_080aa260(void *o) __asm__("FUN_080aa260");

int rc_release(struct rc_obj *o)
{
    struct rc_count *c = &o->c;
    int r = --c->ref;

    if (r == 0)
        if (o != 0)
            o->vt->destroy(o);
    return r;
}

int rc_vthunk_080ac5a0(void **o)
{
    char *v = *(char **)o;

    return rc_release((struct rc_obj *)((char *)o + *(int *)(v - 16)));
}

int rc_vthunk_080ac5c0(void **o)
{
    char *v = *(char **)o;

    return f_080aa080((char *)o + *(int *)(v - 20));
}

int rc_thunk_080ac5e0(char *o)
{
    return f_080aa080(o - 4);
}

int rc_vthunk_080ac600(void **o)
{
    char *v = *(char **)o;

    return f_080aa260((char *)o + *(int *)(v - 20));
}

int rc_thunk_080ac620(char *o)
{
    return f_080aa260(o - 4);
}
