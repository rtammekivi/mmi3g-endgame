/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: malloc=0x08045300 calloc=0x08045510 realloc=0x080457d4 free=0x08045e64 */
extern "C" {
void *malloc(unsigned n);
void *calloc(unsigned n, unsigned size);
void *realloc(void *p, unsigned n);
void free(void *p);
}

void *nv_socket_new() __asm__("FUN_0816d8a0");

int nv_socket_create_instance(void **out) __asm__("FUN_0816fe80");
int nv_socket_create_instance(void **out)
{
    if (!out)
        return 0x8000000a;
    *out = nv_socket_new();
    return 0;
}

void *nv_malloc(unsigned n) __asm__("FUN_0816fec0");
void *nv_malloc(unsigned n)
{
    return malloc(n);
}

void *nv_calloc(unsigned n) __asm__("FUN_0816fee0");
void *nv_calloc(unsigned n)
{
    return calloc(1, n);
}

void *nv_realloc(void *p, unsigned n) __asm__("FUN_0816ff00");
void *nv_realloc(void *p, unsigned n)
{
    return realloc(p, n);
}

void nv_free(void *p) __asm__("FUN_0816ff20");
void nv_free(void *p)
{
    free(p);
}
