/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nedl_wcmd {
    int type;
    int arg;
    int v[5];
    int x28;
    int x32;
    float f;
};

struct nedl_guard {
    int x[2];
};

int nedl_worker_post(void *self, struct nedl_wcmd *c) __asm__("FUN_0809f7c0");
void nedl_guard_enter(struct nedl_guard *g, void *mtx) __asm__("FUN_08165640");
void nedl_guard_leave(struct nedl_guard *g) __asm__("FUN_08165740");

int nedl_worker_cmd0(void *self, int a, const int *p) __asm__("FUN_0809f900");
int nedl_worker_cmd1(void *self) __asm__("FUN_0809f940");
int nedl_worker_cmd2(void *self) __asm__("FUN_0809f980");
int nedl_worker_cmd3(void *self, float f) __asm__("FUN_0809f9c0");
unsigned long long nedl_worker_get(char *self) __asm__("FUN_0809fa00");

int nedl_worker_cmd0(void *self, int a, const int *p)
{
    struct nedl_wcmd c;
    unsigned int i;
    c.arg = a;
    c.x28 = 0;
    c.x32 = 0;
    c.type = 0;
    for (i = 0; i < 5; i++)
        c.v[i] = p[i];
    return nedl_worker_post(self, &c);
}

int nedl_worker_cmd1(void *self)
{
    struct nedl_wcmd c;
    c.x28 = 0;
    c.x32 = 0;
    c.arg = 0;
    c.type = 1;
    return nedl_worker_post(self, &c);
}

int nedl_worker_cmd2(void *self)
{
    struct nedl_wcmd c;
    c.x28 = 0;
    c.x32 = 0;
    c.arg = 0;
    c.type = 2;
    return nedl_worker_post(self, &c);
}

int nedl_worker_cmd3(void *self, float f)
{
    struct nedl_wcmd c;
    c.x28 = 0;
    c.x32 = 0;
    c.arg = 0;
    c.type = 3;
    c.f = f;
    return nedl_worker_post(self, &c);
}

unsigned long long nedl_worker_get(char *self)
{
    struct nedl_guard g;
    unsigned long long r;
    nedl_guard_enter(&g, self + 0xf4);
    r = *(unsigned int *)(self + 0xf0);
    nedl_guard_leave(&g);
    return r;
}
