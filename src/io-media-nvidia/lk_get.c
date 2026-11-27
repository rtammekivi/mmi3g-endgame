/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct lk_pair {
    int a, b;
};

struct lk_guard {
    int x[2];
};

struct lk_obj {
    int pad;
    struct lk_pair val;
    char mutex[1];
};

void lk_guard_init(struct lk_guard *g, void *m) __asm__("FUN_08165640");
void lk_guard_fini(struct lk_guard *g) __asm__("FUN_08165740");

int lk_get(struct lk_obj *o, struct lk_pair *out) __asm__("FUN_080b0620");
int lk_get(struct lk_obj *o, struct lk_pair *out)
{
    struct lk_guard g;

    lk_guard_init(&g, o->mutex);
    *out = o->val;
    lk_guard_fini(&g);
    return 0;
}
