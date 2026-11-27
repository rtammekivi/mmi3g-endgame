/* asmtree-cflags: -gcc=2.95 -O2 */
struct hook_tab {
    char pad[180];
    void (*fn)(void);
};

struct hook_obj {
    int f0;
    int f4;
    int f8;
    int f12;
    struct hook_tab *tab;
};

void FUN_0808f560(struct hook_obj *o)
{
    void (*fn)(void) = o->tab->fn;

    if (fn)
        fn();
}
