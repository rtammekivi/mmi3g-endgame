/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void GPhoneFlags_Set(unsigned char *f, const unsigned char *in) __asm__("FUN_08167494");

void GPhoneFlags_Set(unsigned char *f, const unsigned char *in)
{
    memcpy(f, in, 4);
}
