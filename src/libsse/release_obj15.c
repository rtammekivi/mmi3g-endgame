typedef struct {
    void *f0;
    void *f4;
    char pad[64];
} Ent;

typedef struct {
    char pad0[28];
    int f28;
    char pad32[4];
    int f36;
    char pad40[8];
    int f48;
    int f52;
    Ent *f56;
    void **f60;
    char pad64[12];
    void **f76;
    void *f80;
    void **f84;
    void **f88;
    char pad92[8];
    void **f100;
    int f104;
    void ***f108;
    void ***f112;
    char pad116[8];
    void *f124[3];
    void *f136;
    void **f140;
} Obj15;

typedef struct {
    void *f0;
} Aux15;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void free_all(void *a, int n, void **arr);
extern void free_all2(void *a, int n, int m, void ***arr);
extern void call_27180(void *o, void *b);

int release_obj15(void *a, Obj15 **p, Aux15 **q)
{
    Aux15 *t;
    Obj15 *o;
    int i, k;

    if (q != 0 && (t = *q) != 0) {
        fn_27180(a, t->f0);
        fn_27180(a, t);
        *q = 0;
    }
    if (p != 0 && *p != 0) {
        o = *p;
        if (o->f140 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->f140[i]);
            fn_27180(a, o->f140);
        }
        if (o->f48 != 0) {
            if (o->f56 != 0) {
                for (k = 0; k < o->f52; k++) {
                    fn_27180(a, o->f56[k].f0);
                    fn_27180(a, o->f56[k].f4);
                }
                fn_27180(a, o->f56);
            }
            free_all(a, o->f28, o->f60);
        }
        fn_27180(a, o->f80);
        if (o->f36 != 1) {
            free_all(a, o->f28, o->f76);
            free_all(a, o->f28, o->f84);
            free_all(a, o->f28, o->f88);
        }
        free_all(a, o->f28 - 1, o->f100);
        free_all2(a, o->f28 - 1, o->f104, o->f108);
        free_all2(a, o->f28 - 1, o->f104, o->f112);
        call_27180(a, o->f136);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
