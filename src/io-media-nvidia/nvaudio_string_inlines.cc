/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct alloc {
    char c;
};

struct str_rep {
    int length;
    int capacity;
    int refcount;
};

struct str {
    char *p;
};

struct quad {
    int a;
    int b;
    int c;
    int d;
};

extern char vt_a[] __asm__("d_0829bda8");

int exchange_and_add(volatile int *mem, int val) __asm__("FUN_080629e8");
void str_rep_destroy(struct str_rep *r, const alloc &a) __asm__("FUN_08063618");
void alloc_base_dtor(void *a) __asm__("FUN_080638ec");

void alloc_copy(void *a, const void *b) __asm__("FUN_08062f68");
struct str_rep *str_rep_of(struct str *s) __asm__("FUN_08062f74");
char *str_data(struct str *s) __asm__("FUN_08062f90");
void str_rep_dispose(struct str_rep *r, const alloc &a) __asm__("FUN_08062fa0");
void alloc_dtor(void *a) __asm__("FUN_08062fd8");
void set_vt_a(void **p) __asm__("FUN_08062ff4");
void quad_init(struct quad *q) __asm__("FUN_08063008");

void alloc_copy(void *a, const void *b)
{
}

struct str_rep *str_rep_of(struct str *s)
{
    return &((struct str_rep *)str_data(s))[-1];
}

char *str_data(struct str *s)
{
    return s->p;
}

void str_rep_dispose(struct str_rep *r, const alloc &a)
{
    if (exchange_and_add(&r->refcount, -1) <= 0)
        str_rep_destroy(r, a);
}

void alloc_dtor(void *a)
{
    alloc_base_dtor(a);
}

void set_vt_a(void **p)
{
    *p = vt_a;
}

void quad_init(struct quad *q)
{
    q->a = 0;
    q->b = 0;
    q->c = 0;
    q->d = 0;
}
