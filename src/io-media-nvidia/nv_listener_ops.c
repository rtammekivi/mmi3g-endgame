/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
struct vobj {
    void **vt;
};

struct it_ret {
    void *n;
};

struct it_ret set_insert(void *set, void **hint, struct vobj **v) __asm__("FUN_080b5a40");
void set_erase(void *set, void **v) __asm__("FUN_080b5a80");

int add_listener(char *p, struct vobj *l) __asm__("FUN_080b4200");
int remove_listener(char *p, struct vobj *l) __asm__("FUN_080b4260");

int add_listener(char *p, struct vobj *l)
{
    void **s = (void **)(p + 0xd4);
    void *h = *s;

    set_insert(s, &h, &l);
    ((void (*)(struct vobj *, float))l->vt[2])(l, *(float *)(p + 0xd8));
    return 0;
}

int remove_listener(char *p, struct vobj *l)
{
    set_erase(p + 0xd4, (void **)&l);
    return 0;
}
