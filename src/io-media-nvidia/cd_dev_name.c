/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
extern const char s_082a62a4[] __asm__("s_082a62a4");
void str_assign(void *p, const char *s) __asm__("FUN_080b72e0");
int cd_dev_name(void *a, void *b) __asm__("FUN_080a8f80");

int cd_dev_name(void *a, void *b)
{
    str_assign(b, s_082a62a4);
    return 0;
}
