/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneFlags_Init(unsigned char *f) __asm__("FUN_08167440");

int GPhoneFlags_Init(unsigned char *f)
{
    StarRec_PAL_memset(f, 0, 4);
    return 0;
}
