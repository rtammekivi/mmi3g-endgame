/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

void GPhoneFlags_Get(unsigned char *f, unsigned char *out) __asm__("FUN_08167478");

void GPhoneFlags_Get(unsigned char *f, unsigned char *out)
{
    memcpy(out, f, 4);
}
