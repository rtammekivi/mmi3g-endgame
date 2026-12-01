/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void sd_dtor(void **p) __asm__("FUN_08266d00");
void sd_dtor(void **p)
{
    p[1] = (void *)0x082bb72c;
    p[0] = (void *)0x082bb6a4;
}

void sd_dtor_thunk(char *p) __asm__("FUN_08266d20");
void sd_dtor_thunk(char *p)
{
    sd_dtor((void **)(p - 4));
}
