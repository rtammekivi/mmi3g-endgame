typedef struct {
    void *f0;
    void *f4;
    char pad[72 - 8];
} Ent;

typedef struct {
    char pad[12];
    int f12;
    Ent *f16;
    char pad2[36 - 20];
    void *f36;
    void **f40;
} Obj;

typedef struct {
    char pad[4];
    void *f4;
    void *f8;
} Aux;

extern void pool_free(void *a, void *b);
extern void call_27180(void *a, void *b);

int release_obj8(void *a, Obj **p, Aux **q)
{
    int i, j;

    if (q != 0 && *q != 0) {
        pool_free(a, (*q)->f4);
        pool_free(a, (*q)->f8);
        pool_free(a, *q);
        *q = 0;
    }
    if (p == 0 || *p == 0)
        return 0;
    if ((*p)->f40 != 0) {
        for (i = 0; i < 32; i++)
            pool_free(a, (*p)->f40[i]);
        pool_free(a, (*p)->f40);
    }
    call_27180(a, (*p)->f36);
    if ((*p)->f16 != 0) {
        for (j = 0; j < (*p)->f12; j++) {
            pool_free(a, (*p)->f16[j].f0);
            pool_free(a, (*p)->f16[j].f4);
        }
        pool_free(a, (*p)->f16);
    }
    pool_free(a, *p);
    *p = 0;
    return 0;
}
