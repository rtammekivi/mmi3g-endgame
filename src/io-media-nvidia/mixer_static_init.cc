/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct route {
    int id;
    int busy;
    int input;
};

#define DBG ((void *)0x08380734)

extern struct route nv_routes[5] __asm__("d_083806f8");

void route_init(struct route *r) __asm__("FUN_0804f802");
void nv_dbg_ctor(void *d) __asm__("FUN_0804f90c");
void nv_dbg_dtor(void *d) __asm__("FUN_0804f8ec");

void nv_static_init(int init, int prio) __asm__("FUN_0804f32c");

void nv_static_init(int init, int prio)
{
    if (prio == 0xffff && init == 1) {
        struct route *p = nv_routes;
        struct route *q = p;
        int n = 4;

        if (n != -1)
            do {
                route_init(q);
                q++;
            } while (--n != -1);
    }
    if (prio == 0xffff && init == 1)
        nv_dbg_ctor(DBG);
    if (prio == 0xffff && init == 0)
        nv_dbg_dtor(DBG);
}
