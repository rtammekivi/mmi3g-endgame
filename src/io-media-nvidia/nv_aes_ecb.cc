/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern "C" void _ZdlPv(void *p);

struct fn_aes;
void fn_aes_enc_block(fn_aes *a, const unsigned char *in, unsigned char *out) __asm__("FUN_08184300");
void fn_aes_dec_block(fn_aes *a, const unsigned char *in, unsigned char *out) __asm__("FUN_08184f80");
int fn_aes_set_key(fn_aes *a, const unsigned char *key, unsigned bits) __asm__("FUN_08183e60");
void fn_aes_dtor1(fn_aes *a) __asm__("FUN_08183e20");
void fn_aes_ddtor(fn_aes *a) __asm__("fn_aes_ddtor");
__asm__(".set fn_aes_ddtor, FUN_08183e20 + 0x20");

unsigned fn_aes_encrypt(fn_aes *a, const unsigned char *in, unsigned char *out, unsigned len) __asm__("FUN_08185c60");
unsigned fn_aes_encrypt(fn_aes *a, const unsigned char *in, unsigned char *out, unsigned len)
{
    if (len & 15)
        return 0x8000000a;
    for (unsigned i = 0; i < len; i += 16)
        fn_aes_enc_block(a, in + i, out + i);
    return 0;
}

unsigned fn_aes_decrypt(fn_aes *a, const unsigned char *in, unsigned char *out, unsigned len) __asm__("FUN_08185cc0");
unsigned fn_aes_decrypt(fn_aes *a, const unsigned char *in, unsigned char *out, unsigned len)
{
    if (len & 15)
        return 0x8000000a;
    for (unsigned i = 0; i < len; i += 16)
        fn_aes_dec_block(a, in + i, out + i);
    return 0;
}

void fn_aes_th_dtor1(char *p)
{
    fn_aes_dtor1((fn_aes *)(p + *(int *)(*(char **)p - 24)));
}

void fn_aes_th_ddtor(char *p)
{
    fn_aes_ddtor((fn_aes *)(p + *(int *)(*(char **)p - 24)));
}

int fn_aes_th_set_key(char *p, const unsigned char *key, unsigned bits)
{
    return fn_aes_set_key((fn_aes *)(p + *(int *)(*(char **)p - 12)), key, bits);
}

unsigned fn_aes_th_encrypt(char *p, const unsigned char *in, unsigned char *out, unsigned len)
{
    return fn_aes_encrypt((fn_aes *)(p + *(int *)(*(char **)p - 16)), in, out, len);
}

unsigned fn_aes_th_decrypt(char *p, const unsigned char *in, unsigned char *out, unsigned len)
{
    return fn_aes_decrypt((fn_aes *)(p + *(int *)(*(char **)p - 20)), in, out, len);
}

void fn_aes_base_dtor(void **p)
{
    *p = (void *)0x082b84a0;
}

void fn_aes_base_ddtor(void **p)
{
    *p = (void *)0x082b84a0;
    _ZdlPv(p);
}
