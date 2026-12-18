typedef struct {
    char pad[16];
    char f16[8];
    char f24[8];
    char f32[4];
    void *f36;
    void *f40;
    void *f44;
} Tree;

int release_box(void *a, void *pp);
static void pool_free(void *a, void *b);

void release_tree(void *a, Tree **pp)
{
    Tree *t;

    if (pp != 0 && (t = *pp) != 0) {
        release_box(a, t->f32);
        release_box(a, t->f24);
        release_box(a, t->f16);
        pool_free(a, t->f44);
        pool_free(a, t->f36);
        pool_free(a, t->f40);
        pool_free(a, t);
        *pp = 0;
    }
}
