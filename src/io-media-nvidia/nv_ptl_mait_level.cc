/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct pm_tables {
    char head[8];
    unsigned short level[8][100];
    int pad;
    int count;
};

unsigned short pm_level(pm_tables *t, int country, int level) __asm__("FUN_08269e00");
unsigned short pm_level(pm_tables *t, int country, int level)
{
    if (t->count == 0)
        return 0xffff;
    return t->level[8 - level][country];
}

void pm_dtor(void **p) __asm__("FUN_08269e40");
void pm_dtor(void **p)
{
    *p = (void *)0x082bb72c;
}

void pm_delete(void *p) __asm__("_ZdlPv");
void pm_dtor_delete(void **p) __asm__("FUN_08269e60");
void pm_dtor_delete(void **p)
{
    *p = (void *)0x082bb72c;
    pm_delete(p);
}
