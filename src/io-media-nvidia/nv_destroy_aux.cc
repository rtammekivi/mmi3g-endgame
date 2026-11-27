/* asmtree-cflags: -O0 -fomit-frame-pointer -nopad */
struct false_type {
};

void destroy_aux(void *a, void *b, false_type t) __asm__("FUN_08063758");

void destroy_aux(void *a, void *b, false_type t)
{
}
