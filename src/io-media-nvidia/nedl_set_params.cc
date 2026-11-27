/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_guard {
    int x[2];
    nedl_guard(void *mtx);
    ~nedl_guard();
};

void nedl_guard_enter(nedl_guard *g, void *mtx) __asm__("FUN_08165640");
void nedl_guard_leave(nedl_guard *g) __asm__("FUN_08165740");

inline nedl_guard::nedl_guard(void *mtx) { nedl_guard_enter(this, mtx); }
inline nedl_guard::~nedl_guard() { nedl_guard_leave(this); }

struct nedl_params {
    int pad[6];
    long a, b, c, d, e;
};

void nedl_set_params(char *self, int a, int b, int c, int d, int e) __asm__("FUN_0809a700");

void nedl_set_params(char *self, int a, int b, int c, int d, int e)
{
    nedl_guard g(self + 0x508);
    nedl_params *v = (nedl_params *)(self + 0x4fc);
    v->a = a;
    v->b = b;
    v->c = c;
    v->d = d;
    v->e = e;
}
