/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct false_type {
};

struct vec {
    void *start;
    void *finish;
    void *end;
};

void destroy_aux(void *a, void *b, false_type t) __asm__("FUN_08063758");
void vec_base_dtor(struct vec *v) __asm__("FUN_08063c70");

void vec_dtor(struct vec *v) __asm__("FUN_080635c4");
void destroy_range(void *a, void *b) __asm__("FUN_080635f4");

void vec_dtor(struct vec *v)
{
    destroy_range(v->start, v->finish);
    vec_base_dtor(v);
}

void destroy_range(void *a, void *b)
{
    destroy_aux(a, b, false_type());
}
